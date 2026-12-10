# Kuznix68k

A small, from-scratch operating system for the 68000, aimed first at the
original 128 KiB Macintosh. It is **not a Linux port**: a Macintosh-aware
loader, a compact kernel, a read-only filesystem, a minimal shell, and one
BusyBox-style multicall executable (`kxbox`) holding the applets.

## Status: early scaffold (0.1.0)

| Part | State |
|------|-------|
| Flat executable format + validating loader | done, unit-tested on host |
| KXFS read-only filesystem + image builder | done, unit-tested on host |
| Syscall layer (read/write/open/close/lseek/brk/fstat/exit, private readdir) | done, unit-tested on host |
| Shell + applets `hello echo cat ls help` | done, run through a hosted HAL |
| Macintosh boot blocks, VIA/SCC/IWM drivers, framebuffer console | **not started** |
| m68k trap entry, crt0, linker script, cross build | **not started** (libkx has an untested `trap #0` stub) |
| 64 MB platform profile | **not started** (separate target by design) |

Nothing here has run on a Macintosh or a Mac emulator yet. Everything that is
tested runs on the host with `make test`. See [docs/STATUS.md](docs/STATUS.md).

## Build and test (host)

    make test        # builds the hosted kernel, unit tests, and a shell test
    make image       # build/kx.img
    build/kx_host build/kx.img

    kx> hello
    Hello, world!
    kx> echo a b
    a b

Requires a C99 compiler, `make`, and Python 3.

## Layout

    include/   public headers (config, errno, syscall ABI, exe + fs formats, HAL)
    kernel/    filesystem, exec loader, syscalls, shell, boot
    libkx/     tiny libc-like layer for applets (trap #0 on m68k)
    applets/   the kxbox multicall binary
    host/      hosted HAL for development and tests
    arch/      notes for the m68k and mac128k ports
    tools/     mkexe.py (flat exe), mkkxfs.py (filesystem image)
    docs/      design, memory map, status

## Compatibility

The syscall interface reuses familiar Linux numbers for source familiarity but
is a **private ABI**: it is source-compatible in spirit, not Linux/m68k ABI
compatible, and cannot run existing Linux binaries. A 68000 has no MMU, so
applets are trusted and share one address space.

## License

MIT. See [LICENSE](LICENSE).
