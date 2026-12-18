import struct, os
COMP=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROOT=os.path.abspath(os.path.join(COMP,'..','..','..'))
p=os.path.join(ROOT,'target_dump','btf_sysfs.bin')
d=open(p,'rb').read()
magic,ver,flags,hdr_len,type_off,type_len,str_off,str_len=struct.unpack_from('<HBBIIIII',d,0)
types_blob=d[hdr_len+type_off:hdr_len+type_off+type_len]
strs=d[hdr_len+str_off:hdr_len+str_off+str_len]
def s(off):
    e=strs.find(b'\0',off); return strs[off:e].decode('utf-8','replace') if off < len(strs) else '?'
KIND={0:'UNKN',1:'INT',2:'PTR',3:'ARRAY',4:'STRUCT',5:'UNION',6:'ENUM',7:'FWD',8:'TYPEDEF',9:'VOLATILE',10:'CONST',11:'RESTRICT',12:'FUNC',13:'FUNC_PROTO',14:'VAR',15:'DATASEC',16:'FLOAT',17:'DECL_TAG',18:'TYPE_TAG',19:'ENUM64'}
pos=0; tid=1; types={}
while pos < len(types_blob):
    name_off,info,size_type=struct.unpack_from('<III',types_blob,pos); pos+=12
    vlen=info&0xffff; kind=(info>>24)&0x1f; kflag=(info>>31)&1
    rec={'id':tid,'name':s(name_off),'kind':KIND.get(kind,kind),'vlen':vlen,'kflag':kflag,'size_type':size_type}
    if kind==1: rec['extra']=struct.unpack_from('<I',types_blob,pos)[0]; pos+=4
    elif kind==3: rec['extra']=struct.unpack_from('<III',types_blob,pos); pos+=12
    elif kind in (4,5):
        rec['members']=[(s(no),mt,mo) for no,mt,mo in (struct.unpack_from('<III',types_blob,pos+12*i) for i in range(vlen))]; pos+=12*vlen
    elif kind==6:
        rec['vals']=[(s(no),val) for no,val in (struct.unpack_from('<Ii',types_blob,pos+8*i) for i in range(vlen))]; pos+=8*vlen
    elif kind==13:
        rec['params']=[(s(no),pt) for no,pt in (struct.unpack_from('<II',types_blob,pos+8*i) for i in range(vlen))]; rec['ret']=size_type; pos+=8*vlen
    elif kind==14: rec['linkage']=struct.unpack_from('<I',types_blob,pos)[0]; pos+=4
    elif kind==15:
        rec['vars']=[tuple(struct.unpack_from('<III',types_blob,pos+12*i)) for i in range(vlen)]; pos+=12*vlen
    elif kind==17: pos+=4
    elif kind==19:
        rec['vals64']=[struct.unpack_from('<III',types_blob,pos+12*i) for i in range(vlen)]; pos+=12*vlen
    types[tid]=rec; tid+=1

def tname(tid,depth=0):
    if tid==0: return 'void'
    t=types.get(tid)
    if not t: return f'?{tid}'
    k=t['kind']; n=t['name']
    if k=='PTR': return tname(t['size_type'],depth+1)+' *'
    if k=='CONST': return 'const '+tname(t['size_type'],depth+1)
    if k=='VOLATILE': return 'volatile '+tname(t['size_type'],depth+1)
    if k in ('TYPEDEF','TYPE_TAG'):
        if k=='TYPEDEF' and n: return n
        return tname(t['size_type'],depth+1)
    if k=='ARRAY':
        el,idx,ne=t['extra']; return f'{tname(el,depth+1)}[{ne}]'
    if k in ('STRUCT','UNION'):
        return ('struct ' if k=='STRUCT' else 'union ')+ (n or f'anon{tid}')
    if k=='FUNC': return 'func '+n
    if k=='INT': return n or f'int{tid}'
    if k=='ENUM': return 'enum '+(n or f'anon{tid}')
    if k=='FWD': return ('struct ' if t['kflag']==0 else 'union ')+n
    return f'{k}:{n}'

def print_type(tid, seen=None):
    t=types[tid]
    print(f'--- type {tid} {t["kind"]} {t["name"]} size/type={t["size_type"]} -> {tname(tid)}')
    if 'members' in t:
        for n,mt,mo in t['members']:
            print(f'    {mo//8:#x} {n}: {tname(mt)} (tid {mt})')
    if 'params' in t:
        print('    params:', [(n,tname(pt),pt) for n,pt in t['params']], 'ret', t['ret'], tname(t['ret']))
    if 'vals' in t: print('    vals',t['vals'])
    if 'vars' in t: print('    vars',t['vars'])

wanted_names=['dev_pagemap_create_lazy','dev_pagemap_ensure_lazy','dev_pagemap_release_lazy','dev_pagemap_add_lazy_stats','dev_pagemap_lazy_percpu_release','dev_pagemap_percpu_release','dev_pagemap_lazy_stat_show','dev_pagemap_lazy_sysfs_init','dev_pagemap_lazy_sysfs_release','pmem_lazy_release','get_dev_pagemap']
for t in types.values():
    if t['kind']=='FUNC' and t['name'] in wanted_names:
        print('\nFUNC',t['name'],'tid',t['id'],'proto',t['size_type'])
        print_type(t['size_type'])
print('\n=== key structs/types ===')
for tid in [494,628,713,312,20396,14278,114380,114381,114383,114384,653,1048,1036,114382]:
    if tid in types: print_type(tid)
print('\n=== all lazy-name types ===')
for t in types.values():
    if 'lazy' in t['name'].lower() and t['kind'] in ('FUNC','VAR','STRUCT','TYPEDEF'):
        print(t['id'],t['kind'],t['name'],t['size_type'])
