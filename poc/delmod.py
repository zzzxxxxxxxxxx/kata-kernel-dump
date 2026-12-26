import ctypes,sys
libc=ctypes.CDLL(None,use_errno=True)
n=sys.argv[1].encode()
r=libc.syscall(176,n,0)
print("delete_module rc=%d errno=%d(%s)"%(r,ctypes.get_errno(),__import__('os').strerror(ctypes.get_errno())))
