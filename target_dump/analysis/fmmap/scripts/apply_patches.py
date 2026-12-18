#!/usr/bin/env python3
"""Apply documented single-byte patches to original module segments (originals untouched)."""
import os, csv, json
BASE = os.path.dirname(os.path.abspath(__file__))
COMP = os.path.dirname(BASE)
ROOT = os.path.abspath(os.path.join(COMP, '..', '..', '..'))
EXT = os.path.join(ROOT, 'target_dump', 'modules', 'extracted')
FIX = os.path.join(COMP, 'artifacts', 'fixed')
SEGMENTS = {
    ('fmmap', 'text'): ('fmmap.text.bin', 0xffffffffc0201000),
    ('fmmap', 'data'): ('fmmap.data.bin', 0xffffffffc0204000),
    ('fmmap', 'rodata'): ('fmmap.rodata.bin', 0xffffffffc0206000),
    ('fmmap', 'ro_ai'): ('fmmap.ro_ai.bin', 0xffffffffc0208000),
    ('virtio_fmmap', 'text'): ('virtio_fmmap.text.bin', 0xffffffffc020f000),
    ('virtio_fmmap', 'data'): ('virtio_fmmap.data.bin', 0xffffffffc0211000),
    ('virtio_fmmap', 'rodata'): ('virtio_fmmap.rodata.bin', 0xffffffffc0213000),
}
os.makedirs(FIX, exist_ok=True)
data = {k: bytearray(open(os.path.join(EXT, f), 'rb').read()) for k, (f, va) in SEGMENTS.items()}
with open(os.path.join(COMP, 'artifacts', 'patches.tsv'), newline='') as fp:
    rows = list(csv.DictReader(fp, delimiter='\t'))
for r in rows:
    key = (r['module'], r['segment'])
    if key not in data:
        raise SystemExit(f'unknown segment {key}')
    f, base = SEGMENTS[key]
    off = int(r['va'], 16) - base
    buf = data[key]
    if not (0 <= off < len(buf)):
        raise SystemExit(f'offset out of range {r}')
    old = int(r['old'], 16); new = int(r['new'], 16)
    if buf[off] != old:
        raise SystemExit(f'old byte mismatch at {r["va"]}: file={buf[off]:#x} expected={old:#x}')
    buf[off] = new
for (mod, seg), (f, base) in SEGMENTS.items():
    out = os.path.join(FIX, f.replace('.bin', '.bin'))
    # normalize output names: fmmap.text.bin etc already match
    open(out, 'wb').write(data[(mod, seg)])
    print('wrote', out, 'patches=', sum(1 for r in rows if (r['module'], r['segment']) == (mod, seg)))
print('total patches:', len(rows))
