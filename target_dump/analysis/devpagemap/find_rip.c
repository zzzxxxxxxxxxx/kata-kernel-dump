#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
int main(){
 FILE*f=fopen("target_dump/fixed/direct_fixed.bin","rb");
 long sz=54525952; unsigned char*d=malloc(sz); fread(d,1,sz,f); fclose(f);
 uint64_t base=0xffffffff81000000ULL; long end=0x1000000;
 struct { const char* n; uint64_t off; } T[]={
  {"lazy_pagemap",0x11f5678},{"&lazy->lock",0x11f5685},{"mm/dev_pagemap_lazy.c",0x11f5691},
  {"failures",0x11f56a7},{"active_bytes",0x11f56b0},{"active_subsections",0x11f56bd},{"total_subsections",0x11f56d0},
  {"failed_to_create_stats",0x1258080},{"pmem_lazy_release",0x1258003},{"lazy_pagemap_param",0x105ae10}};
 int nt=sizeof(T)/sizeof(T[0]);
 for(int i=0;i<nt;i++){
  uint64_t va=base+T[i].off; int cnt=0;
  for(long p=0;p<end-4;p++){
   int32_t disp=*(int32_t*)(d+p);
   if((uint64_t)((int64_t)base+p+4+disp)==va){ if(cnt<20) printf("RIP %s fieldoff=%#lx va=%#llx disp=%d\n",T[i].n,p,(unsigned long long)(base+p+4+disp),disp); cnt++; }
  }
  printf("TOTAL %s %d\n",T[i].n,cnt);
 }
 return 0;
}
