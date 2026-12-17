#define _GNU_SOURCE
#include <sched.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
static void wf(const char*p,const char*s){int f=open(p,O_WRONLY);if(f>=0){write(f,s,strlen(s));close(f);}}
int main(){setbuf(stdout,0);mkdir("/host/probe_open_dir",0777);int d=open("/host/probe_open_dir",O_RDONLY|O_DIRECTORY);printf("d=%d errno=%d\n",d,errno);uid_t u=getuid();gid_t g=getgid();if(unshare(CLONE_NEWUSER|CLONE_NEWNET)<0){perror("unshare");return 1;}wf("/proc/self/setgroups","deny");char b[64];sprintf(b,"0 %d 1",u);wf("/proc/self/uid_map",b);sprintf(b,"0 %d 1",g);wf("/proc/self/gid_map",b);int f=openat(d,"newfile",O_CREAT|O_WRONLY|O_TRUNC,0644);printf("openat f=%d errno=%d (%s)\n",f,errno,strerror(errno));if(f>=0)write(f,"hi",2);int f2=open("/host/probe_open_dir/newfile2",O_CREAT|O_WRONLY|O_TRUNC,0644);printf("open f2=%d errno=%d (%s)\n",f2,errno,strerror(errno));if(f2>=0)write(f2,"hi",2);return 0;}
