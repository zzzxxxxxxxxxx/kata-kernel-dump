#define _GNU_SOURCE
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <dirent.h>

static char report[65536];
static size_t rlen;
static void say(const char *fmt, ...) {
  va_list ap; va_start(ap, fmt);
  rlen += vsnprintf(report + rlen, sizeof(report) - rlen, fmt, ap);
  va_end(ap);
}
static void dump_file(const char *path, const char *prefix) {
  char buf[8192]; int fd = open(path, O_RDONLY);
  if (fd < 0) { say("%s: open %s failed: %s\n", prefix, path, strerror(errno)); return; }
  int n = read(fd, buf, sizeof(buf)-1); close(fd);
  if (n < 0) { say("%s: read %s failed\n", prefix, path); return; }
  buf[n] = 0;
  char *save = NULL;
  for (char *ln = strtok_r(buf, "\n", &save); ln; ln = strtok_r(NULL, "\n", &save)) {
    if (!strncmp(ln, "MemTotal:", 9) || !strncmp(ln, "MemFree:", 8) ||
        !strncmp(ln, "MemAvailable:", 13) || !strncmp(ln, "Buffers:", 8) ||
        !strncmp(ln, "Cached:", 7) || !strncmp(ln, "SReclaimable:", 13) ||
        !strncmp(ln, "nr_free_pages ", 14) || !strncmp(ln, "nr_zone_device", 14) ||
        !strncmp(ln, "nr_inactive_anon", 16) || !strncmp(ln, "nr_active_file", 14) ||
        !strncmp(ln, "meminfo", 7) || strstr(ln, "memmap"))
      say("%s: %s\n", prefix, ln);
  }
}
static void show_lazy(const char *tag) {
  static const char *names[] = {"total_subsections","active_subsections","active_bytes","failures"};
  for (unsigned i = 0; i < 4; i++) {
    char p[256], b[128];
    snprintf(p, sizeof p, "/sys/kernel/lazy_pagemap/pmem0/%s", names[i]);
    int fd = open(p, O_RDONLY);
    if (fd < 0) { say("%s: lazy %s open failed errno=%d\n", tag, names[i], errno); continue; }
    int n = read(fd, b, sizeof b - 1); close(fd);
    if (n < 0) n = 0; b[n] = 0;
    if (n > 0 && b[n-1] == 10) b[n-1] = 0;
    say("%s: lazy %s=%s\n", tag, names[i], b);
  }
}
static void show_iomem(void) {
  FILE *f = fopen("/proc/iomem", "r"); char b[512];
  if (!f) return;
  while (fgets(b, sizeof b, f))
    if (strstr(b, "pmem") || strstr(b, "Persistent") || strstr(b, "System RAM")) say("iomem: %s", b);
  fclose(f);
}
int main(void) {
  char rep[256] = "/host/pmem_report.txt";
  const char *tag = getenv("TAG");
  if (tag) snprintf(rep, sizeof(rep), "/host/pmem_report_%s.txt", tag);
  say("== PMEM TEST tag=%s ==\n", tag ? tag : "none");
  dump_file("/proc/meminfo", "meminfo_pre");
  dump_file("/proc/vmstat", "vmstat_pre");
  show_iomem();
  show_lazy("pre");
  mkdir("/mnt", 0755);
  int rc = mount("/dev/pmem0", "/mnt", "ext4", 0, "dax=always,rw");
  say("mount /dev/pmem0 rc=%d errno=%d (%s)\n", rc, rc ? errno : 0, rc ? strerror(errno) : "ok");
  if (rc == 0) {
    dump_file("/proc/meminfo", "meminfo_mounted");
    show_lazy("mounted");
    int fd = open("/mnt/data.bin", O_RDONLY);
    say("open /mnt/data.bin fd=%d errno=%d\n", fd, fd<0 ? errno : 0);
    if (fd >= 0) {
      char *buf = malloc(1 << 20);
      ssize_t total = 0, n;
      while ((n = read(fd, buf, 1 << 20)) > 0) total += n;
      say("read data.bin total=%zd lastn=%zd errno=%d\n", total, n, errno);
      close(fd); free(buf);
      int mfd = open("/mnt/data.bin", O_RDONLY);
      void *m = mmap(NULL, 64 << 20, PROT_READ, MAP_SHARED, mfd, 0);
      if (m != MAP_FAILED) {
        volatile unsigned char s = 0;
        for (size_t i = 0; i < (64u << 20); i += 4096) s += ((unsigned char*)m)[i];
        say("mmap read sum=%u\n", s);
        munmap(m, 64 << 20);
      } else say("mmap failed errno=%d\n", errno);
      close(mfd);
    }
    show_lazy("after_read");
    dump_file("/proc/meminfo", "meminfo_after_read");
    int wfd = open("/mnt/write_test.bin", O_CREAT|O_RDWR|O_TRUNC, 0644);
    if (wfd >= 0) {
      char *buf = malloc(1 << 20); memset(buf, 0x5a, 1 << 20);
      ssize_t w = write(wfd, buf, 1 << 20); say("write 1M ret=%zd errno=%d\n", w, errno);
      fsync(wfd); lseek(wfd, 0, SEEK_SET);
      memset(buf, 0, 1 << 20); ssize_t r = read(wfd, buf, 1 << 20);
      say("readback ret=%zd first=%02x errno=%d\n", r, (unsigned char)buf[0], errno);
      close(wfd); free(buf);
    } else say("create write_test failed errno=%d\n", errno);
    show_lazy("after_write");
    dump_file("/proc/meminfo", "meminfo_after_write");
    if (getenv("TEST_UNBIND")) {
      int urc = umount2("/mnt", MNT_DETACH);
      say("umount rc=%d errno=%d\n", urc, urc ? errno : 0);
      DIR *d = opendir("/sys/bus/virtio/drivers/virtio_pmem");
      struct dirent *de;
      while (d && (de = readdir(d))) {
        if (strncmp(de->d_name, "virtio", 6)) continue;
        char ub[256];
        snprintf(ub, sizeof ub, "/sys/bus/virtio/drivers/virtio_pmem/unbind");
        int ufd = open(ub, O_WRONLY);
        if (ufd >= 0) {
          ssize_t wr = write(ufd, de->d_name, strlen(de->d_name));
          say("unbind %s write=%zd errno=%d\n", de->d_name, wr, errno);
          close(ufd);
        } else say("open unbind failed errno=%d\n", errno);
        break;
      }
      if (d) closedir(d);
      sleep(1);
      show_lazy("after_unbind");
      dump_file("/proc/meminfo", "meminfo_after_unbind");
    }
  }
  int out = open(rep, O_WRONLY|O_CREAT|O_TRUNC, 0644);
  if (out >= 0) { write(out, report, rlen); close(out); }
  write(1, report, rlen);
  return 0;
}
