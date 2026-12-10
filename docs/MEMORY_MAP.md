# Memory budget (128 KiB Macintosh) - planning envelope, NOT a final map

| Use | Allowance |
|-----|-----------|
| Framebuffer | 22 KiB |
| Resident kernel and shared runtime | 24 KiB |
| Active applet and its data | 16 KiB |
| Kernel and application stacks | 6 KiB |
| Filesystem metadata and descriptor tables | 4 KiB |
| Disk and console buffers | 4 KiB |
| Low memory, ROM-owned state, sound, hardware reservations | 20 KiB |
| Heap and safety margin | 32 KiB |

Confirm every region against the real boot state and Macintosh memory map
before fixing linker addresses. The display buffer must never be given to the
general heap. Enforce kernel/applet size limits at build time and record
stack and heap high-water marks at runtime.
