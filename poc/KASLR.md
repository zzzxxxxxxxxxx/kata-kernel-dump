# Per-boot KASLR on this guest (measured, 2026-12-26)

The chain in `lpe.c` used to hardcode `_text = 0xffffffff81000000`. That only
worked on the first three boots. Measurements across reboots:

| boot | `_text` | PTI | notes |
|---|---|---|---|
| #1–#3 | `0xffffffff81000000` | off (`mitigations=off` effective) | chain worked 3/3 |
| #4 | `0xffff87ff81000000` | **on** (`Oops: SMP PTI`) | 5-level paging, high KASLR slot |
| #5 | (re-randomised again) | on | `0xffff87ff81000003` faults |

So: **the base must be discovered on every boot.** Brute-forcing
`0xffffffff81000000 + k*2MB` (512 candidates) is useless — the image lands in
the LA57 high range, outside that grid.

## What works

1. `KBASE=<base>` + `STAGE=probe` → verifies `nft_immediate_ops[0]` and the
   `pop rdi; ret` bytes; prints `PROBE_OK`. No oops means the base is right.
2. `ALLUPD=<direct-map addr>` → bootstrap read channel that needs **no** text
   address: every sprayed `msg_msg` points at the same mapped address and
   `stream_update()` rewrites all mtypes, so whichever msg owns the dangling
   slot gets the new pointer. Verified: reading `0xffff80801ba18068`→`0x04`,
   `0xffff80800e962900`→`0xc0`.
3. With (2), `_text` can be located by content: `"initcall_blacklist"` sits at
   image offset `0x1000000`; then read the relocated pointer at
   image+`0x12342c0` (`nft_immediate_ops.eval`) and
   `base = value - 0xffffffff81aa0bd0`.

## What is still open

`page_offset_base` (direct map) is randomised per boot too (`ffff8080…`,
`ffff8a80…`), is 1 GB-aligned, and the RAM mapping has holes around
`0x80000000` (32-bit MMIO aperture), which makes a naive 2 MB scan die on the
first hole. The scan scripts (`findbase.sh`, `fb2.sh`, `fb3.sh`) already do
content-based hit testing; they need hole-tolerant chunking (skip on fault)
before the whole pipeline can run unattended in one shot.
