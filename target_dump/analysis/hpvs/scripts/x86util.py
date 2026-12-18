import ctypes, ctypes.util, json
from ctypes import *
lib=CDLL('libcapstone.so.5')
class CsInsn(Structure):
    _fields_=[('id',c_uint),('address',c_uint64),('size',c_uint16),('bytes',c_ubyte*24),('mnemonic',c_char*32),('op_str',c_char*160),('detail',c_void_p)]
lib.cs_open.argtypes=[c_int,c_int,POINTER(c_size_t)]
lib.cs_open.restype=c_int
lib.cs_disasm.argtypes=[c_size_t,POINTER(c_ubyte),c_size_t,c_uint64,c_size_t,POINTER(POINTER(CsInsn))]
lib.cs_disasm.restype=c_size_t
lib.cs_free.argtypes=[POINTER(CsInsn),c_size_t]
lib.cs_close.argtypes=[POINTER(c_size_t)]
lib.cs_option.argtypes=[c_size_t,c_int,c_void_p]
hdl=c_size_t()
assert lib.cs_open(3,8,byref(hdl))==0
def disasm(buf, addr, count=0):
    n=len(buf); arr=(c_ubyte*n).from_buffer_copy(buf)
    ins=POINTER(CsInsn)()
    cnt=lib.cs_disasm(hdl,arr,n,addr,count,byref(ins))
    out=[]
    for i in range(cnt):
        x=ins[i]
        out.append({'addr':x.address,'size':x.size,'bytes':bytes(x.bytes[:x.size]),'mnemonic':x.mnemonic.decode('latin1'),'op_str':x.op_str.decode('latin1')})
    if cnt: lib.cs_free(ins,cnt)
    return out
if __name__=='__main__':
    import sys
    b=bytes.fromhex(sys.argv[1]) if len(sys.argv)>1 else b'\x48\x89\xef\xe8\x13\xb0\xf6\xc0'
    for x in disasm(b,0xffffffffc0219000): print(hex(x['addr']),x['bytes'].hex(),x['mnemonic'],x['op_str'])