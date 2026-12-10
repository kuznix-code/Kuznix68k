# Design

## Goal
A small 68000 OS: Macintosh-aware loader, compact kernel, read-only
filesystem, minimal shell, one multicall executable of small applets.

## Hardware facts that drive the design
- Original Macintosh: 7.8336 MHz 68000, 128 KiB RAM, memory-mapped ROM and
  devices, 512x342 monochrome display (21,888-byte framebuffer).
- The 68000 has a 24-bit external address bus (16 MiB max). A stock 128K
  Macintosh cannot use 64 MB of RAM; a 64 MB build needs a different platform
  (wider address space, bank switching, or an emulator with a suitable memory
  model). It is a separate target, not a config option.
- No MMU: no process isolation. Applets are trusted, one at a time, in a
  shared address space.

## Compatibility levels (do not conflate)
1. Source compatibility with selected Linux-style calls: a small library. **This project.**
2. Linux/m68k syscall ABI compatibility: needs real numbers, trap entry,
   register conventions and struct layouts. Out of scope.
3. Running existing Linux binaries: not provided by either of the above.

## Startup path
Macintosh ROM and boot blocks -> kernel loader -> kernel (exceptions, memory,
console, files, syscalls) -> shell and multicall launcher -> applets.

## Executable format (flat, big-endian)
28-byte header: magic `KX68`, u16 version, u16 flags, u32 entry (offset in
text), u32 text, u32 data, u32 bss, u32 stack; then text+data. Built on the
host from ELF/raw output by `tools/mkexe.py`. The loader bounds-checks with
64-bit arithmetic, loads at the fixed applet region, clears bss, and jumps.
No dynamic linking.

## Filesystem (KXFS, read-only, big-endian)
16-byte header (`KXFS`, version, count, reserved, total size), 32-byte entries
(24-byte name, offset, length), then data. Entries are bounds-checked against
the image size. Only the selected applet is loaded.

## Syscalls (private ABI)
`exit read write open close lseek brk fstat` plus private `readdir`.
Unimplemented numbers return `-ENOSYS`. Every user buffer is validated
against the applet's permitted range. On m68k: `trap #0`, number in d0,
args in d1-d3, result in d0.

## Boot-time targets
Measure separately: power-on to prompt, kernel entry to prompt, and (emulator)
launch to prompt. The ROM does startup work before the kernel runs, so kernel
work alone cannot guarantee a power-on target. The 30-second target for the
128 KB machine is a goal to measure, not a claim. For a 64 MB profile, never
clear or test all RAM at boot.
