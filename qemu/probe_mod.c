#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>

static void readfile(const char *path, char *buf, size_t n) {
    FILE *f = fopen(path, "r");
    if (!f) { snprintf(buf, n, "<open failed>"); return; }
    if (!fgets(buf, n, f)) buf[0] = 0;
    fclose(f);
    size_t l = strlen(buf);
    while (l && (buf[l-1]=='\n'||buf[l-1]=='\r')) buf[--l]=0;
}

int main(void) {
    char line[1024];
    FILE *f = fopen("/proc/modules", "r");
    printf("== /proc/modules ==\n");
    if (f) {
        while (fgets(line, sizeof(line), f)) fputs(line, stdout);
        fclose(f);
    }
    f = fopen("/proc/modules", "r");
    if (!f) return 0;
    while (fgets(line, sizeof(line), f)) {
        char name[128];
        if (sscanf(line, "%127s", name) != 1) continue;
        printf("== module %s ==\n", name);
        char path[512], buf[256];
        snprintf(path, sizeof(path), "/sys/module/%s/coresize", name);
        readfile(path, buf, sizeof(buf)); printf("coresize=%s\n", buf);
        snprintf(path, sizeof(path), "/sys/module/%s/initsize", name);
        readfile(path, buf, sizeof(buf)); printf("initsize=%s\n", buf);
        snprintf(path, sizeof(path), "/sys/module/%s/initstate", name);
        readfile(path, buf, sizeof(buf)); printf("initstate=%s\n", buf);
        snprintf(path, sizeof(path), "/sys/module/%s/sections", name);
        DIR *d = opendir(path);
        if (d) {
            struct dirent *de;
            while ((de = readdir(d))) {
                if (!strcmp(de->d_name, ".") || !strcmp(de->d_name, "..")) continue;
                char sp[768], val[128];
                snprintf(sp, sizeof(sp), "%s/%s", path, de->d_name);
                readfile(sp, val, sizeof(val));
                printf("  section %-40s %s\n", de->d_name, val);
            }
            closedir(d);
        } else printf("  (no sections dir)\n");
    }
    fclose(f);
    printf("== kallsyms module syms ==\n");
    f = fopen("/proc/kallsyms", "r");
    if (f) {
        while (fgets(line, sizeof(line), f)) {
            if (strstr(line, "[testmod]")) fputs(line, stdout);
        }
        fclose(f);
    }
    return 0;
}
