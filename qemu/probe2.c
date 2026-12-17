#include <stdio.h>
#include <string.h>
int main(){
  const char *fs[]={"/proc/iomem","/proc/kallsyms","/sys/kernel/btf/vmlinux","/proc/modules","/sys/kernel/notes",0};
  for(int i=0;fs[i];i++){
    FILE *f=fopen(fs[i],"r"); if(!f){perror(fs[i]);continue;}
    printf("== %s ==\n", fs[i]);
    char line[512]; int n=0, hits=0;
    while(fgets(line,sizeof line,f)){
      if(i==0){ if(n<40) fputs(line,stdout); n++; }
      else if(i==1){ n++; if(strstr(line,"__SCK__")||strstr(line,"__SCT__")){ if(hits<5) printf("HIT %s",line); hits++; } }
      else { if(n<10) fputs(line,stdout); n++; }
    }
    printf("-- total lines=%d hits=%d\n",n,hits);
    fclose(f);
  }
  return 0;
}