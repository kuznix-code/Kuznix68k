#include "kx.h"
#ifdef __mc68000__
long kx_sys(long n, long a, long b, long c)
{
    register long d0 __asm__("d0") = n;
    register long d1 __asm__("d1") = a;
    register long d2 __asm__("d2") = b;
    register long d3 __asm__("d3") = c;
    __asm__ volatile("trap #0" : "+r"(d0) : "r"(d1), "r"(d2), "r"(d3) : "memory", "cc");
    return d0;
}
#else
long kx_sys(long n, long a, long b, long c) { return kx_syscall(n, a, b, c); }
#endif
long kx_write(int fd, const void *buf, long len) { return kx_sys(KX_SYS_WRITE, fd, (long)(intptr_t)buf, len); }
long kx_read(int fd, void *buf, long len)  { return kx_sys(KX_SYS_READ, fd, (long)(intptr_t)buf, len); }
long kx_open(const char *p, int fl)        { return kx_sys(KX_SYS_OPEN, (long)(intptr_t)p, fl, 0); }
long kx_close(int fd)                      { return kx_sys(KX_SYS_CLOSE, fd, 0, 0); }
long kx_lseek(int fd, long o, int w)       { return kx_sys(KX_SYS_LSEEK, fd, o, w); }
long kx_fstat(int fd, struct kx_stat *st)  { return kx_sys(KX_SYS_FSTAT, fd, (long)(intptr_t)st, 0); }
long kx_readdir(int i, struct kx_dirent *d){ return kx_sys(KX_SYS_READDIR, i, (long)(intptr_t)d, 0); }
void kx_exit(int status) { kx_sys(KX_SYS_EXIT, status, 0, 0); for (;;) ; }
size_t kx_strlen(const char *s) { size_t n = 0; while (s[n]) n++; return n; }
int kx_strcmp(const char *a, const char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return (unsigned char)*a - (unsigned char)*b;
}
long kx_puts(const char *s)
{
    kx_write(1, s, (long)kx_strlen(s));
    return kx_write(1, "\n", 1);
}
void kx_putu(unsigned long v)
{
    char b[12]; int i = 11;
    b[i] = 0;
    do { b[--i] = (char)('0' + v % 10); v /= 10; } while (v);
    kx_write(1, b + i, 11 - i);
}
