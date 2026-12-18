#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 const char*path="target_dump/fixed/direct_fixed.bin";
 FILE*f=fopen(path,"rb"); if(!f){perror(path);return 1;}
 fseek(f,0,SEEK_END); long sz=ftell(f); fseek(f,0,SEEK_SET);
 unsigned char*d=malloc(sz); if(fread(d,1,sz,f)!=(size_t)sz)return 2; fclose(f);
 uint64_t base=0xffff87ff81000000ULL;
 long text_end=0x1000000;
 for(int a=1;a<argc;a++){
  uint64_t t=strtoull(argv[a],0,0);
  printf("TARGET %#llx\n",(unsigned long long)t);
  int n=0;
  for(long p=0;p<text_end-4;p++){
   int32_t disp=*(int32_t*)(d+p);
   uint64_t va=(uint64_t)((int64_t)(base+p+4)+disp);
   if(va==t){ printf("  RIP32 at file %#lx VA %#llx (field off in instr unknown, nextip base+%#lx)\n",p,(unsigned long long)(base+p),p+4); if(++n>=40)break; }
  }
  printf("  rip_total_shown %d\n",n);
  int m=0;
  for(long p=0;p+8<=sz;p++){
   uint64_t v=*(uint64_t*)(d+p);
   if(v==t){ printf("  ABS64 at file %#lx VA %#llx\n",p,(unsigned long long)(base+p)); if(++m>=40)break; }
  }
  printf("  abs_total_shown %d\n",m);
 }
 return 0;
}