# Status and roadmap

Done (host-tested via `make test`): flat exe validation, KXFS, syscall layer,
shell, `hello echo cat ls help`, image tools, CI.

Next, in order (from the design milestones):
1. m68k cross toolchain: crt0, linker script, trap #0 entry, build `kxbox`
   as a real flat executable; test in a 68000 CPU emulator (a CPU emulator is
   not a Macintosh hardware emulator).
2. Hello, world! on the framebuffer or an SCC serial console.
3. Syscall trap tests: register preservation, bad buffers, unsupported calls.
4. Load and run one real flat applet, reclaim memory on exit.
5. Keyboard and floppy, via understood ROM services or own drivers.
6. Measure RAM high-water marks and boot phases on the 128 KB target.
7. Separate 64 MB platform profile with its own loader and memory map.

Known gaps: the hosted HAL runs applets in-process (the loaded image is
validated but not executed); `hal_user_range_ok` is permissive on the host.
No Macintosh hardware code exists yet; none of the device register details
have been verified, so none are included.
