import json
base=0xffff87ff81000000
src='target_dump/fixed/direct_fixed.bin'
out='target_dump/analysis/devpagemap/_work/direct_lazy_work.bin'
P=json.load(open('target_dump/analysis/devpagemap/_work/patches.json'))
data=bytearray(open(src,'rb').read())
for p in P:
 off=p['file_offset']; old=int(p['old'],16); new=int(p['new'],16)
 if data[off]!=old:
  raise SystemExit(f'bad old at {off:#x}: file={data[off]:#x} patch={old:#x}')
 data[off]=new
open(out,'wb').write(data)
print('patched',len(P),'bytes ->',out)
