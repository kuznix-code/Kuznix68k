#include "kx_sys.h"
#include "kx_fs.h"
#include "kx_hal.h"
#include "kernel.h"

static void puts_(const char *s) { while (*s) hal_console_putc(*s++); }

int kx_boot(void)
{
    kx_sys_reset();
    if (kxfs_mount() < 0) { puts_("kx: cannot mount filesystem\n"); return 1; }
    puts_("Kuznix68k " KX_VERSION "\n");
    kx_shell();
    return 0;
}
