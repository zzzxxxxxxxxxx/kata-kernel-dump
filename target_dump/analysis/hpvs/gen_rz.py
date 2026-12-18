import sys
T=open('/home/zzx/projects/kata-kernel-dump/target_dump/modules/extracted/hpvs_030507.text.bin','rb').read(); B=0xffffffffc023e000
out=[]
for a in sys.argv[1:]:
 va_s,label=(a.split('=',1)+[a])[:2] if '=' in a else (a,a)
 va=int(va_s,16); o=va-B
 body=va+6 if 0<=o<len(T) and T[o:o+6]==b'\x0f\x1f\x44\x00\x00\x90' else va
 out+=['### %s 0x%x 0x%x'%(label,va,body),'s 0x%x'%body,'af','pdg']
open('key_030507.rz','w').write('\n'.join(out)+'\n'); print('gen',len(out)//4)
