import struct,re,bisect,sys
fn='build/linux-6.6.95/vmlinux'
d=open(fn,'rb').read()
e_phoff=struct.unpack_from('<Q',d,0x20)[0]
e_phentsize=struct.unpack_from('<H',d,0x36)[0]
e_phnum=struct.unpack_from('<H',d,0x38)[0]
segs=[]
for i in range(e_phnum):
 o=e_phoff+i*e_phentsize
 p_type,p_flags=struct.unpack_from('<II',d,o)
 p_offset,p_vaddr,p_paddr,p_filesz,p_memsz,p_align=struct.unpack_from('<QQQQQQ',d,o+8)
 if p_type==1: segs.append((p_offset,p_offset+p_filesz,p_vaddr))
syms=[]
for line in open('build/linux-6.6.95/System.map'):
 parts=line.split()
 if len(parts)>=3:
  syms.append((int(parts[0],16),parts[2]))
syms.sort(); addrs=[a for a,n in syms]
def va_to_off(va):
 for o,e,v in segs:
  if v<=va<v+(e-o): return o+(va-v)
 return None
def off_to_va(off):
 for o,e,v in segs:
  if o<=off<e: return v+(off-o)
 return None
def name_at(va):
 i=bisect.bisect_right(addrs,va)-1
 if i>=0: return syms[i]
 return (0,'?')
if __name__=='__main__':
 parts=sys.argv[1].split()
 rx=b''.join(b'.' if p=='??' else bytes([int(p,16)]) for p in parts)
 hits=[]
 for m in re.finditer(rx,d,re.DOTALL):
  off=m.start(); va=off_to_va(off)
  if va is None: continue
  hits.append((va,name_at(va),off))
  if len(hits)>=20: break
 for va,(sa,n),off in hits:
  print(hex(va), n, f'base={sa:#x} delta={va-sa:#x} off={off:#x}')
