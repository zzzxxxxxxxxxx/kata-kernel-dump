import struct, mmap, sys, os
try:
 import numpy as np
except Exception:
 np=None
COMP=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROOT=os.path.abspath(os.path.join(COMP,'..','..','..'))
p=os.path.join(ROOT,'target_dump','kimage.full.bin')
base=0xffffffff81000000
d=open(p,'rb').read()
targets={
 'lazy_pagemap':0x11f5678,
 '&lazy->lock':0x11f5685,
 'mm/dev_pagemap_lazy.c':0x11f5691,
 'failures':0x11f56a7,
 'active_bytes':0x11f56b0,
 'active_subsections':0x11f56bd,
 'total_subsections':0x11f56d0,
 'failed_to_create_stats':0x1258080,
 'pmem_lazy_release':0x1258003,
 'lazy_pagemap_param':0x105ae10,
}
# absolute 8-byte pointer scan over whole file
for name,off in targets.items():
 va=base+off
 needle=struct.pack('<Q',va)
 hits=[]; pos=0
 while True:
  i=d.find(needle,pos)
  if i<0: break
  hits.append(i); pos=i+1
 print('ABS8',name,hex(va),'hits',[(hex(h),hex(base+h)) for h in hits[:20]],'total',len(hits))
# rip-relative scan over .text [0,0x1000000)
text_end=0x1000000
if np is not None:
 arr=np.frombuffer(d[:text_end],dtype=np.uint32)
 # disp field at offset i, next ip = base+i+4, need target - (base+i+4)
 idx=np.arange(len(arr),dtype=np.int64)
 for name,off in targets.items():
  va=base+off
  want=(va - base - 4 - idx) & 0xffffffff
  m=np.nonzero(arr==want.astype(np.uint32))[0]
  print('RIP',name,hex(va),'hits',[(hex(int(i)),hex(base+int(i))) for i in m[:30]],'total',len(m))
else:
 print('no numpy')
