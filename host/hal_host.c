/* Hosted HAL: lets the kernel, filesystem, syscalls, shell and applets run
 * and be tested on a development machine. Applets run in-process. */
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <string.h>
#include "kx_hal.h"
#include "kx_errno.h"
#include "kx_config.h"
#include "../applets/kxbox.h"

static FILE *image;
static jmp_buf exit_jmp;
static int exit_status;

int hal_host_open_image(const char *path)
{
    image = fopen(path, "rb");
    return image ? 0 : -1;
}

void hal_console_putc(char c) { putchar(c); fflush(stdout); }
int hal_console_getc(void) { int c = getchar(); return c == EOF ? -1 : c; }

int hal_storage_read(uint32_t off, void *buf, uint32_t len)
{
    if (!image) return -KX_EIO;
    if (fseek(image, (long)off, SEEK_SET) != 0) return -KX_EIO;
    if (fread(buf, 1, len, image) != len) return -KX_EIO;
    return 0;
}

/* Hosted applets use host stack buffers, so only reject obviously bad
 * pointers here. The m68k backend checks the real applet region instead. */
int hal_user_range_ok(const void *p, size_t n) { (void)n; return p != NULL; }

int hal_exec(const uint8_t *entry, int argc, char **argv)
{
    (void)entry; /* image was loaded and validated; run the built-in multicall */
    if (setjmp(exit_jmp) == 0) return kxbox_main(argc, argv);
    return exit_status;
}

void hal_applet_exit(int status) { exit_status = status; longjmp(exit_jmp, 1); }
void hal_halt(void) { exit(0); }
