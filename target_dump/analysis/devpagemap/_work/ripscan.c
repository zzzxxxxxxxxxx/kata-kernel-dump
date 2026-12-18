#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
int main(int argc,char**argv){
 FILE*f=fopen("/home/zzx/projects/kata-kernel-dump/target_dump/fixed/direct_fixed.bin","rb");
 long sz=54525952; unsigned char*d=malloc(sz); fread(d,1,sz,f); fclose(f);
 uint64_t base=0xffff87ff81000000ULL;
 for(int a=1;a<argc;a++){
  uint64_t va=strtoull(argv[a],0,16); int cnt=0;
  for(long p=0;p<sz-4;p++){
   int32_t disp; memcpy(&disp,d+p,4);
   uint64_t tgt=base+(uint64_t)p+4+(int64_t)disp;
   if(tgt==va){ printf("%s %#lx va=%#llx\n",argv[a],p,(unsigned long long)tgt); if(++cnt>50) break; }
  }
  printf("TOTAL %s %d\n",argv[a],cnt);
 }
 return 0;
}
