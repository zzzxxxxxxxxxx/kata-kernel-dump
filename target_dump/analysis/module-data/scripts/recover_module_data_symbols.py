#!/usr/bin/env python3
"""从模块 dump 生成 (1) 语义符号表 (2) 数据引用地图 CSV"""
import json, struct, bisect, collections, csv, os
_HERE = os.path.dirname(os.path.abspath(__file__))
# 默认按仓库内相对位置解析: scripts -> module-data -> analysis -> target_dump
BASE = os.environ.get('TD_BASE') or os.path.abspath(os.path.join(_HERE, '../../..'))
OUT = os.environ.get('TD_OUT') or os.path.abspath(os.path.join(_HERE, '../artifacts'))
SH = 0x780000000000
KS = (0xffffffff81000000 - SH, 0xffffffff834cac00 - SH)

mj = json.load(open(BASE + '/modules/module_bases.json'))
M = {m['name']: m for m in mj}
for m in M.values():
    m['mem'] = {k: (int(v[0], 16) if isinstance(v[0], str) else v[0], v[1]) for k, v in m['mem'].items()}
    m['mod'] = int(m['mod'], 16) if isinstance(m['mod'], str) else m['mod']

ka, kn = [], []
for line in open(BASE + '/symbols/symbols.runtime.map'):
    p = line.split()
    if len(p) >= 3 and p[0].startswith('ffff'):
        ka.append(int(p[0], 16)); kn.append(p[2])
o = sorted(zip(ka, kn)); ka = [a for a, _ in o]; kn = [n for _, n in o]


def ksym(v):
    i = bisect.bisect_right(ka, v) - 1
    return (kn[i], v - ka[i]) if i >= 0 else ('?', 0)


def norm(v):
    return v - SH if 0xffffffff80000000 <= v < 0xffffffffffffffff else v


def blob(mod, seg):
    f = {'TEXT': 'text', 'RO': 'rodata', 'DATA': 'data', 'RO_AI': 'ro_ai'}[seg]
    try:
        return open('%s/modules/extracted/%s.%s.bin' % (BASE, mod, f), 'rb').read()
    except FileNotFoundError:
        return b''


def loc(mod, v):
    for seg, (b, s) in M[mod]['mem'].items():
        if b and b <= v < b + s:
            return seg, v - b
    return None, None


def rdstr(mod, va):
    seg, off = loc(mod, norm(va))
    if seg is None:
        return None
    d = blob(mod, seg)
    if not d or off + 2 > len(d):
        return None
    t = d[off:off + 80].split(b'\0')[0]
    if 2 <= len(t) <= 72 and all(32 <= c < 127 for c in t):
        try:
            return t.decode()
        except UnicodeDecodeError:
            return None
    return None


os.makedirs(OUT, exist_ok=True)
syms = []
refs_rows = []

md = None
import capstone
from capstone.x86 import X86_OP_MEM, X86_REG_RIP

for mod in ('elkeid', 'hpvs_030507', 'hpvs_proxy', 'fmmap', 'virtio_fmmap'):
    th = M[mod]['mod']
    # 1) 模块参数表
    for seg in ('DATA', 'RO_AI', 'RO'):
        d = blob(mod, seg)
        for off in range(0, len(d) - 0x28, 8):
            v = struct.unpack('<Q', d[off:off + 8])[0]
            if not v or norm(struct.unpack('<Q', d[off + 8:off + 16])[0]) != th:
                continue
            perm = struct.unpack('<Q', d[off + 0x18:off + 0x20])[0] & 0xffff
            if perm > 0o777:
                continue
            s = rdstr(mod, v)
            if (mod, off) == ('hpvs_030507', 0xac50):
                s = 'max_iova_size'   # rodata 0x2388 单字节损坏（'m' -> 0x00），人工修复
            if s:
                syms.append((M[mod]['mem'][seg][0] + off + SH, 'd', s, 0x28, mod, 'module_param perm=0o%o' % perm))
    # 2) 内核函数指针槽
    d = blob(mod, 'DATA')
    for off in range(0, len(d) - 7, 8):
        v = norm(struct.unpack('<Q', d[off:off + 8])[0])
        if KS[0] <= v < KS[1]:
            n, dl = ksym(v)
            syms.append((M[mod]['mem']['DATA'][0] + off + SH, 'd', '%s%s' % (n, '' if dl == 0 else '+0x%x' % dl),
                         8, mod, '内核函数指针槽'))
    # 3) 引用地图
    if md is None:
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
        md.detail = True; md.skipdata = True
    text = blob(mod, 'TEXT'); tb = M[mod]['mem']['TEXT'][0]
    ins = list(md.disasm(text, tb))
    acc = collections.defaultdict(list)
    for i, x in enumerate(ins):
        if x.id == 0:
            continue
        for op in x.operands:
            if op.type == X86_OP_MEM and op.mem.base == X86_REG_RIP:
                t = x.address + x.size + op.mem.disp
                if loc(mod, t)[0] in ('DATA', 'RO_AI'):
                    acc[t].append(x.address)
    for t, lst in acc.items():
        seg, off = loc(mod, t)
        raw = struct.unpack('<Q', blob(mod, seg)[off:off + 8].ljust(8, b'\0'))[0]
        v = norm(raw)
        if v == 0:
            kind = 'NULL'
        elif KS[0] <= v < KS[1]:
            kind = 'kfunc:%s' % ksym(v)[0]
        elif loc(mod, v)[0]:
            kind = 'self:%s' % loc(mod, v)[0]
        elif 0xffff888000000000 <= v < 0xffffc00000000000:
            kind = 'heap'
        elif v < 0x100000000:
            kind = 'scalar:0x%x' % v
        else:
            kind = 'other:0x%x' % v
        refs_rows.append([mod, hex(t), seg, hex(off), len(lst), len(set(lst)), kind, hex(raw),
                          ';'.join(hex(a) for a in lst[:8])])

with open(OUT + '/module_semantic_symbols.map', 'w') as f:
    f.write('# 模块语义符号表（离线从 core dump 恢复；真正的 .symtab 数据符号已被内核丢弃）\n')
    f.write('# 地址 = 静态 canonical 地址 = 运行时 - 0x7800_0000_0000\n')
    f.write('# 格式: 地址 类型 名字 大小 [模块]  说明\n')
    for a, t, n, s, m, note in sorted(syms):
        f.write('0x%x %s %s %d\t[%s]  # %s\n' % (a, t, n, s, m, note))

with open(OUT + '/module_datarefs.csv', 'w', newline='') as f:
    w = csv.writer(f)
    w.writerow(['module', 'target_addr', 'seg', 'off', 'refs', 'distinct_insn', 'value_kind', 'value_raw', 'insn_addrs'])
    w.writerows(refs_rows)

print('semantic symbols: %d 条 -> %s/module_semantic_symbols.map' % (len(syms), OUT))
print('data refs: %d 行 -> %s/module_datarefs.csv' % (len(refs_rows), OUT))
c = collections.Counter(r[0] for r in refs_rows)
print('按模块:', dict(c))
