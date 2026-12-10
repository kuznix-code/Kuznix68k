Planned: Macintosh boot blocks, ROM-assisted bring-up, framebuffer console,
keyboard, floppy, and a hal_user_range_ok that checks the applet region.
Verify every device address against the Macintosh memory map first; do not
probe I/O addresses like RAM (some accesses have side effects). Not
implemented yet.
