#ifndef LIBKX_H
#define LIBKX_H
#include <stddef.h>
#include "kx_sys.h"
/* Tiny libc-like layer for applets. On m68k it traps into the kernel;
 * in hosted builds it calls the kernel function directly. */
long kx_sys(long n, long a, long b, long c);
long kx_write(int fd, const void *buf, long len);
long kx_read(int fd, void *buf, long len);
long kx_open(const char *path, int flags);
long kx_close(int fd);
long kx_lseek(int fd, long off, int whence);
long kx_fstat(int fd, struct kx_stat *st);
long kx_readdir(int idx, struct kx_dirent *d);
void kx_exit(int status) __attribute__((noreturn));
size_t kx_strlen(const char *s);
int  kx_strcmp(const char *a, const char *b);
long kx_puts(const char *s);          /* writes s and a newline to fd 1 */
void kx_putu(unsigned long v);        /* decimal to fd 1 */
#endif
