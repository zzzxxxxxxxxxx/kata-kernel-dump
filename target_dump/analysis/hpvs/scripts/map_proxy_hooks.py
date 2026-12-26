#!/usr/bin/env python3
# Offline name<->offset mapping for hpvs_proxy functions and vsm_* hook templates.
# Inputs: target_dump/modules/module_symbols.map (core_kallsyms), extracted/hpvs_proxy.text.bin
# Output: artifacts/hpvs_proxy_hooks.tsv
import bisect, os, struct, sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..', '..'))
MAP = os.path.join(ROOT, 'target_dump', 'modules', 'module_symbols.map')
TEXT = os.path.join(ROOT, 'target_dump', 'modules', 'extracted', 'hpvs_proxy.text.bin')
OUT = os.path.join(ROOT, 'target_dump', 'analysis', 'hpvs', 'artifacts', 'hpvs_proxy_hooks.tsv')
TEXT_BASE = 0xffff87ffc0219000  # runtime base; canonical = 0xffffffffc0219000
VSM_BEGIN = TEXT_BASE + 0x17c0
VSM_END = TEXT_BASE + 0x1a00

def main():
    t = open(TEXT, 'rb').read()
    syms = []
    for line in open(MAP):
        if line.startswith('#') or 'hpvs_proxy' not in line:
            continue
        p = line.split()
        addr = int(p[0], 16)
        syms.append((addr, p[1], p[2], int(p[3])))
    syms.sort()
    starts = [s[0] for s in syms]
    # Validate every mapped address is a real function entry in the dumped text.
    legal = 0
    for addr, typ, name, size in syms:
        o = addr - TEXT_BASE
        assert 0 <= o < len(t) - 16, (name, hex(o))
        x = t[o:o+8]
        ok = (x[:6] == b'\x0f\x1f\x44\x00\x00\x90' or
              x[:5] == b'\x00\x1f\x44\x00\x00' or
              x[:6] == b'\x0f\x1f\x44\x00\x00\x00' or
              x[:4] == b'\xf3\x0f\x1e\xfa' or
              x[0] == 0xe8 or x[0] == 0x55)
        assert ok, (name, hex(o), x.hex())
        legal += 1
    # Find callers of vsm_begin_access / vsm_end_access by rel32.
    hooks = []
    for i in range(len(t) - 5):
        if t[i] != 0xe8:
            continue
        rel = struct.unpack_from('<i', t, i + 1)[0]
        tgt = (TEXT_BASE + i + 5 + rel) & 0xffffffffffffffff
        if tgt in (VSM_BEGIN, VSM_END):
            j = bisect.bisect_right(starts, TEXT_BASE + i) - 1
            hooks.append((j, i, 'begin' if tgt == VSM_BEGIN else 'end'))
    by_fn = defaultdict(list)
    for j, off, kind in hooks:
        by_fn[j].append((off, kind))
    rows = []
    for j, evs in sorted(by_fn.items()):
        addr, typ, name, size = syms[j]
        b = [o for o, k in evs if k == 'begin']
        e = [o for o, k in evs if k == 'end']
        assert len(b) == 1 and len(e) == 1, (name, b, e)
        rows.append((addr - TEXT_BASE, name, size, b[0], e[0]))
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, 'w') as f:
        f.write('offset\tname\tsize\tvsm_begin_call\tvsm_end_call\n')
        for o, n, sz, b, e in rows:
            f.write(f'0x{o:x}\t{n}\t{sz}\t0x{b:x}\t0x{e:x}\n')
    print(f'symbols={len(syms)} legal_entries={legal} hook_functions={len(rows)} calls={len(hooks)}')
    print(f'wrote {OUT}')

if __name__ == '__main__':
    main()
