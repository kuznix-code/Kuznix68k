#ifndef KX_HAL_H
#define KX_HAL_H
#include <stdint.h>
#include <stddef.h>
/* Hardware abstraction layer. Backends: host/ (hosted, for testing) and a
 * future arch/mac128k/ backend for the real machine. */
void hal_console_putc(char c);
int  hal_console_getc(void);                 /* -1 on EOF */
int  hal_storage_read(uint32_t off, void *buf, uint32_t len); /* 0 or -KX_E* */
int  hal_user_range_ok(const void *p, size_t n);
/* Run an applet image already loaded at kx_applet_region. */
int  hal_exec(const uint8_t *entry, int argc, char **argv);
void hal_applet_exit(int status) __attribute__((noreturn));
void hal_halt(void) __attribute__((noreturn));
#endif
