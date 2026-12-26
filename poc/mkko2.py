#!/usr/bin/env python3
"""生成"给指定内核地址打 N 字节补丁"的最小 .ko（无外部符号依赖，CR0.WP 清零）"""
import struct, sys

def patch_code(addr, bs):
    c  = b"\x48\xbb" + struct.pack("<Q", addr)          # mov rbx, addr
    c += b"\x0f\x20\xc0"                                # mov rax, cr0
    c += b"\x48\x89\xc2"                                # mov rdx, rax
    c += b"\x48\x25\xff\xff\xfe\xff"                    # and rax, ~0x10000
    c += b"\x0f\x22\xc0"                                # mov cr0, rax
    for i, b in enumerate(bs):
        c += (b"\xc6\x03" if i == 0 else b"\xc6\x43" + bytes([i])) + bytes([b])
    c += b"\x0f\x22\xc2"                                # mov cr0, rdx
    c += b"\x31\xc0\xc3"                                # xor eax,eax; ret
    return c

def build(addr, bs, out, vermagic, name=b"patchmod", code=None):
    text = code if code is not None else patch_code(addr, bs)
    modinfo = b"license=GPL\x00vermagic=" + vermagic.encode() + b"\x00name=" + name + b"\x00"
    MODSZ = 0x4c0
    mod = bytearray(MODSZ)
    mod[0x18:0x18 + len(name)] = name
    strtab = b"\x00init_module\x00__this_module\x00"
    symtab = b"".join(struct.pack("<IBBHQQ", *sym) for sym in [
        (0, 0, 0, 0, 0, 0),
        (1, 0x10, 0, 1, 0, len(text)),
        (13, 0x10, 0, 3, 0, MODSZ),
    ])
    rela = struct.pack("<QQq", 0x138, (1 << 32) | 1, 0)
    shstr = (b"\x00.text\x00.modinfo\x00.gnu.linkonce.this_module\x00.got\x00.got.plt\x00"
             b".symtab\x00.strtab\x00.shstrtab\x00.rela.this_module\x00")
    def off(s):
        return shstr.index(b"\x00" + s + b"\x00") + 1
    secs = [
        (b"", 0, 0, 0, 0, 0),
        (b".text", 1, 0x6, 0, 0, len(text)),
        (b".modinfo", 1, 0x2, 0, 0, len(modinfo)),
        (b".gnu.linkonce.this_module", 1, 0x3, 0, 0, MODSZ),
        (b".got", 1, 0x3, 0, 0, 8),
        (b".got.plt", 1, 0x3, 0, 0, 8),
        (b".symtab", 2, 0, 7, 1, len(symtab)),
        (b".strtab", 3, 0, 0, 0, len(strtab)),
        (b".shstrtab", 3, 0, 0, 0, len(shstr)),
        (b".rela.this_module", 4, 0, 6, 3, len(rela)),
    ]
    chunks = [text, modinfo, bytes(mod), b"\x00" * 8, b"\x00" * 8, symtab, strtab, shstr, rela]
    data = bytearray()
    pos = []
    for ch in chunks:
        while len(data) % 8:
            data += b"\x00"
        pos.append(64 + len(data))
        data += ch
    while len(data) % 8:
        data += b"\x00"
    shoff = 64 + len(data)
    blob = bytearray(64) + data + bytearray(64 * len(secs))
    struct.pack_into("<Q", blob, 40, shoff)                       # e_shoff
    blob[0:7] = b"\x7fELF\x02\x01\x01"
    struct.pack_into("<HHIQQQIHHHHHH", blob, 16,
                     1, 0x3E, 1, 0, 0, shoff, 0, 64, 0, 0, 64, len(secs), 8)
    for i, (nm, typ, fl, lnk, inf, sz) in enumerate(secs):
        ent = 24 if typ in (2, 4) else 0
        struct.pack_into("<IIQQQQIIQQ", blob, shoff + i * 64,
                         0 if i == 0 else off(nm), typ, fl, 0,
                         0 if i == 0 else pos[i - 1], sz, lnk, inf, 1, ent)
    open(out, "wb").write(bytes(blob))
    print("wrote %s  %d bytes  code=%d  target=%#x" % (out, len(blob), len(text), addr))

if __name__ == "__main__":
    vm = "6.6.95.bck.4-rc6-amd64 SMP mod_unload modversions "
    build(int(sys.argv[1], 16), bytes.fromhex(sys.argv[2]),
          sys.argv[3] if len(sys.argv) > 3 else "/tmp/p.ko", vm)
