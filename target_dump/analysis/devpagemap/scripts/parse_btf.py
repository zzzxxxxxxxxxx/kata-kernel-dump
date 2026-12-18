import struct, sys, json, os
COMP=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROOT=os.path.abspath(os.path.join(COMP,'..','..','..'))
p=os.path.join(ROOT,'target_dump','btf_sysfs.bin')
d=open(p,'rb').read()
magic,ver,flags,hdr_len,type_off,type_len,str_off,str_len=struct.unpack_from('<HBBIIIII',d,0)
types_blob=d[hdr_len+type_off:hdr_len+type_off+type_len]
strs=d[hdr_len+str_off:hdr_len+str_off+str_len]
def s(off):
    if off>=len(strs): return '?'
    e=strs.find(b'\0',off)
    return strs[off:e].decode('utf-8','replace')
# kind sizes extra
KIND={0:'UNKN',1:'INT',2:'PTR',3:'ARRAY',4:'STRUCT',5:'UNION',6:'ENUM',7:'FWD',8:'TYPEDEF',9:'VOLATILE',10:'CONST',11:'RESTRICT',12:'FUNC',13:'FUNC_PROTO',14:'VAR',15:'DATASEC',16:'FLOAT',17:'DECL_TAG',18:'TYPE_TAG',19:'ENUM64'}
pos=0; tid=1; types={}
while pos < len(types_blob):
    name_off,info,size_type=struct.unpack_from('<III',types_blob,pos); pos+=12
    vlen=info&0xffff; kind=(info>>24)&0x1f; kflag=(info>>31)&1
    rec={'id':tid,'name':s(name_off),'kind':KIND.get(kind,kind),'vlen':vlen,'kflag':kflag,'size_type':size_type,'pos':pos-12}
    if kind==1: rec['extra']=struct.unpack_from('<I',types_blob,pos)[0]; pos+=4
    elif kind==3:
        rec['extra']=struct.unpack_from('<III',types_blob,pos); pos+=12
    elif kind in (4,5):
        members=[]
        for i in range(vlen):
            no,mt,mo=struct.unpack_from('<III',types_blob,pos); pos+=12
            members.append((s(no),mt,mo))
        rec['members']=members
    elif kind==6:
        vals=[]
        for i in range(vlen):
            no,val=struct.unpack_from('<Ii',types_blob,pos); pos+=8
            vals.append((s(no),val))
        rec['vals']=vals
    elif kind==13:
        params=[]
        for i in range(vlen):
            no,pt=struct.unpack_from('<II',types_blob,pos); pos+=8
            params.append((s(no),pt))
        rec['params']=params; rec['ret']=size_type
    elif kind==14: rec['linkage']=struct.unpack_from('<I',types_blob,pos)[0]; pos+=4
    elif kind==15:
        vars=[]
        for i in range(vlen):
            vt,vo,vs=struct.unpack_from('<III',types_blob,pos); pos+=12
            vars.append((vt,vo,vs))
        rec['vars']=vars
    elif kind==16: pass
    elif kind==17: pos+=4
    elif kind==19:
        for i in range(vlen): pos+=12
    types[tid]=rec; tid+=1
print('types',len(types))
for t in types.values():
    n=t['name']
    if 'lazy' in n.lower() or n in ('dev_pagemap','dev_pagemap_ops','dev_pagemap_lazy_stat','dev_pagemap_lazy_sysfs','dev_pagemap_lazy_attribute','module','percpu_ref'):
        print(t['id'],t['kind'],n,'size/type',t['size_type'],'vlen',t['vlen'],'kflag',t['kflag'])
        if 'members' in t:
            for m in t['members']:
                print('   ',m)
        if 'params' in t:
            print('   ret',t['ret'],'params',t['params'])
        if 'vals' in t:
            print('   vals',t['vals'])
