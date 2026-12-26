#!/usr/bin/env python3
"""加载 .ko，同时把 0x30000000 处的文件映射当接收缓冲"""
import ctypes, os, sys

ko, out, size = sys.argv[1], sys.argv[2], int(sys.argv[3])
libc = ctypes.CDLL(None, use_errno=True)
libc.mmap.restype = ctypes.c_void_p

fd = os.open(out, os.O_RDWR | os.O_CREAT | os.O_TRUNC, 0o644)
os.ftruncate(fd, size)
p = libc.mmap(ctypes.c_void_p(0x30000000), ctypes.c_size_t(size), 3, 0x01, fd, 0)
if p != 0x30000000:
    print("mmap 失败: %r" % p); sys.exit(1)
ctypes.memset(ctypes.c_void_p(0x30000000), 0x41, size)   # 填 0x41 便于识别"没拷到"

buf = open(ko, "rb").read()
r = libc.syscall(175, buf, ctypes.c_ulong(len(buf)), b"")
print("init_module rc=%d errno=%d(%s)" % (r, ctypes.get_errno(), os.strerror(ctypes.get_errno())))
os.fsync(fd)
print("写出 %s %d 字节" % (out, size))
