.PHONY: all clean deps rust check e61 dump dump-bin

CC = gcc
CFLAGS = -O2 -w -static
RUSTFLAGS = --release --target x86_64-unknown-linux-musl
SRC = exploit/exploit.c
RUST_SRC = exploit/exploit.rs
OUT = exploit
RUST_OUT = exploit_rs

# --- kernel .text dump (local extension) ---
# make dump BASE=0xffffffff81000000 N=512
BASE ?= 0xffffffff81000000
N    ?= 512
DUMP_N ?= $(N)

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) -o $@ $<
	@echo "[+] built: $@"

rust: $(RUST_SRC)
	@if command -v rustc >/dev/null 2>&1; then \
		rustc $(RUSTFLAGS) -o $(RUST_OUT) $< 2>/dev/null || \
		rustc --edition 2021 -o $(RUST_OUT) $<; \
		echo "[+] built: $(RUST_OUT)"; \
	else \
		echo "[-] rustc not found. install with: curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh"; \
	fi

check:
	python3 checker.py --detailed

deps:
	bash scripts/install_deps.sh

clean:
	rm -f $(OUT) $(RUST_OUT) e61 text.bin text.asm
	@echo "[+] cleaned"

# Build the variant with arbitrary-read extensions (PROBE_ADDR / SCAN_* / DUMP_*)
e61: exploit_61.c
	$(CC) $(CFLAGS) -o $@ $<
	@echo "[+] built: $@ (extensions: PROBE_ADDR, SCAN_BASE/N, DUMP_BASE/N)"

# Print N qwords starting at BASE, straight from kernel memory
dump: e61
	@DUMP_BASE=$(BASE) DUMP_N=$(DUMP_N) ./e61 check 2>/dev/null | grep -E '^[0-9a-f]{16}:'

# Same, but assemble a raw binary + disassembly for offline analysis
dump-bin: e61
	@DUMP_BASE=$(BASE) DUMP_N=$(DUMP_N) ./e61 check 2>/dev/null | grep -E '^[0-9a-f]{16}:' | \
	  python3 -c "import sys,struct;d=b''.join(struct.pack('<Q',int(l.split(':')[1].strip(),16)) for l in sys.stdin if ':' in l);open('text.bin','wb').write(d);print('wrote text.bin', len(d), 'bytes')"
	@objdump -D -b binary -m i386:x86-64 -M intel text.bin > text.asm 2>/dev/null && echo "[+] wrote text.asm"
