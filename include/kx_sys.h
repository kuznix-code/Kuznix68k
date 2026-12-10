#ifndef KX_SYS_H
#define KX_SYS_H
#include <stdint.h>
#include "kx_config.h"
/* Syscall numbers reuse familiar Linux numbers for source familiarity only.
 * This is a PRIVATE ABI: it is NOT Linux/m68k ABI compatible. */
#define KX_SYS_EXIT    1
#define KX_SYS_READ    3
#define KX_SYS_WRITE   4
#define KX_SYS_OPEN    5
#define KX_SYS_CLOSE   6
#define KX_SYS_LSEEK   19
#define KX_SYS_BRK     45
#define KX_SYS_FSTAT   108
#define KX_SYS_READDIR 200 /* private: list filesystem entries by index */

#define KX_O_RDONLY 0
#define KX_SEEK_SET 0
#define KX_SEEK_CUR 1
#define KX_SEEK_END 2

struct kx_stat    { uint32_t size; uint32_t mode; };
struct kx_dirent  { char name[KX_NAME_MAX]; uint32_t size; };

/* Kernel entry point. Hosted builds call it directly; m68k builds reach it
 * via the trap #0 vector (d0=number, d1..d3=args, result in d0). */
long kx_syscall(long n, long a, long b, long c);
void kx_sys_reset(void);
#endif
