# Kuznix68k build. `make test` builds and tests the hosted configuration.
CC      ?= cc
CFLAGS  ?= -std=c99 -Wall -Wextra -Wpedantic -O2
INC     := -Iinclude -Ikernel -Ilibkx -Iapplets
B       := build
KSRC    := kernel/fs.c kernel/exec.c kernel/syscall.c kernel/shell.c kernel/main.c
CORE    := $(KSRC) libkx/kx.c applets/kxbox.c host/hal_host.c
M68K_CC ?= m68k-elf-gcc

.PHONY: all host image test clean m68k
all: host

host: $(B)/kx_host
$(B)/kx_host: $(CORE) host/main.c | $(B)
	$(CC) $(CFLAGS) $(INC) -o $@ $^
$(B)/test_core: $(CORE) tests/test_core.c | $(B)
	$(CC) $(CFLAGS) $(INC) -o $@ $^

# Hosted image: the "kxbox" entry is a stub blob that the hosted HAL validates
# but does not execute (applets run in-process on the host).
$(B)/kxbox.bin: | $(B)
	printf '\x4e\x75\x4e\x71' > $@   # m68k: rts; nop (placeholder)
$(B)/kxbox: $(B)/kxbox.bin
	python3 tools/mkexe.py $< -o $@ --bss 0 --stack 1024
image: $(B)/kx.img
$(B)/kx.img: $(B)/kxbox tests/motd.txt tools/mkkxfs.py
	python3 tools/mkkxfs.py -o $@ $(B)/kxbox motd.txt=tests/motd.txt

test: $(B)/kx_host $(B)/test_core $(B)/kx.img
	$(B)/test_core $(B)/kx.img
	$(B)/kx_host $(B)/kx.img < tests/shell.in > $(B)/shell.out
	diff -u tests/shell.expected $(B)/shell.out
	@echo "shell test: passed"

# Cross build for the m68k applet side (requires m68k-elf-gcc). Untested on
# real hardware; see docs/STATUS.md.
m68k:
	@which $(M68K_CC) >/dev/null || { echo "need $(M68K_CC)"; exit 1; }
	@echo "m68k kernel/HAL port is not implemented yet; see docs/STATUS.md"; exit 1

$(B):
	mkdir -p $(B)
clean:
	rm -rf $(B)
