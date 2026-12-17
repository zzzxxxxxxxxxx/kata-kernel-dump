#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mount.h>
#include <sys/reboot.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <errno.h>

int main(void) {
  mkdir("/proc", 0555);
  mkdir("/sys", 0555);
  mount("proc", "/proc", "proc", 0, NULL);
  mount("sysfs", "/sys", "sysfs", 0, NULL);
  mkdir("/dev", 0755);
  mount("devtmpfs", "/dev", "devtmpfs", 0, NULL);
  mkdir("/host", 0755);
  if (mount("host0", "/host", "9p", 0, "trans=virtio,version=9p2000.L,msize=262144,rw") < 0)
    perror("mount 9p host0");
  int kofd = open("/testmod.ko", O_RDONLY);
  if (kofd >= 0) {
    long rc = syscall(SYS_finit_module, kofd, "", 0);
    printf("MODULE LOAD rc=%ld errno=%d\n", rc, rc ? errno : 0);
    close(kofd);
  }
  printf("\n== INIT READY ==\n");
  fflush(stdout);
  char *envp[64]; int ne = 0;
  static char envstore[64][512];
  FILE *f = fopen("/env.txt", "r");
  if (f) {
    char line[512];
    while (ne < 63 && fgets(line, sizeof(line), f)) {
      size_t l = strlen(line);
      while (l && (line[l-1]=='\n' || line[l-1]=='\r')) line[--l]=0;
      if (!l || line[0]=='#') continue;
      strncpy(envstore[ne], line, 511);
      envp[ne] = envstore[ne]; ne++;
    }
    fclose(f);
  }
  envp[ne] = NULL;
  pid_t p = fork();
  if (p == 0) {
    char *argv[] = {"/exploit", NULL};
    execve("/exploit", argv, envp);
    perror("execve");
    _exit(127);
  }
  int st = 0; waitpid(p, &st, 0);
  printf("\n== EXPLOIT EXIT status=%d ==\n", st);
  fflush(stdout);
  sync();
  reboot(RB_POWER_OFF);
  return 0;
}
