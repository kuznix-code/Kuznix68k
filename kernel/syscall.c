#include <string.h>
#include "kx_sys.h"
#include "kx_fs.h"
#include "kx_hal.h"
#include "kx_errno.h"

struct fd { int used; int console; struct kxfs_entry e; uint32_t pos; };
static struct fd fds[KX_MAX_FDS];
static uint8_t heap[KX_HEAP_SIZE];
static uint32_t brk_off;

void kx_sys_reset(void)
{
    memset(fds, 0, sizeof fds);
    fds[0].used = fds[1].used = fds[2].used = 1;
    fds[0].console = fds[1].console = fds[2].console = 1;
    brk_off = 0;
}

static int user_ok(const void *p, size_t n)
{
    if (n == 0) return 1;
    if (!p) return 0;
    return hal_user_range_ok(p, n);
}

static struct fd *getfd(long n)
{
    if (n < 0 || n >= KX_MAX_FDS || !fds[n].used) return 0;
    return &fds[n];
}

static long do_read(long n, void *buf, long len)
{
    struct fd *f = getfd(n);
    char *p = buf;
    long i = 0;
    if (!f) return -KX_EBADF;
    if (len < 0) return -KX_EINVAL;
    if (!user_ok(buf, (size_t)len)) return -KX_EFAULT;
    if (f->console) {
        if (n != 0) return -KX_EBADF;
        while (i < len) {           /* line-oriented, like a tty */
            int c = hal_console_getc();
            if (c < 0) break;
            p[i++] = (char)c;
            if (c == '\n') break;
        }
        return i;
    }
    i = kxfs_read(&f->e, f->pos, buf, (uint32_t)len);
    if (i > 0) f->pos += (uint32_t)i;
    return i;
}

static long do_write(long n, const char *buf, long len)
{
    struct fd *f = getfd(n);
    long i;
    if (!f) return -KX_EBADF;
    if (len < 0) return -KX_EINVAL;
    if (!f->console || n == 0) return -KX_EBADF; /* files are read-only */
    if (!user_ok(buf, (size_t)len)) return -KX_EFAULT;
    for (i = 0; i < len; i++) hal_console_putc(buf[i]);
    return len;
}

static long do_open(const char *path, long flags)
{
    char name[KX_NAME_MAX + 1];
    size_t i;
    int slot, r;
    if (!user_ok(path, 1)) return -KX_EFAULT;
    for (i = 0; i <= KX_NAME_MAX; i++) {
        if (!user_ok(path + i, 1)) return -KX_EFAULT;
        name[i] = path[i];
        if (!path[i]) break;
    }
    if (i > KX_NAME_MAX) return -KX_ENOENT;     /* name too long to exist */
    if (flags != KX_O_RDONLY) return -KX_EROFS;
    for (slot = 3; slot < KX_MAX_FDS && fds[slot].used; slot++) ;
    if (slot == KX_MAX_FDS) return -KX_EMFILE;
    r = kxfs_find(name, &fds[slot].e);
    if (r < 0) return r;
    fds[slot].used = 1; fds[slot].console = 0; fds[slot].pos = 0;
    return slot;
}

static long do_lseek(long n, long off, long whence)
{
    struct fd *f = getfd(n);
    long base, np;
    if (!f) return -KX_EBADF;
    if (f->console) return -KX_ESPIPE;
    switch (whence) {
    case KX_SEEK_SET: base = 0; break;
    case KX_SEEK_CUR: base = (long)f->pos; break;
    case KX_SEEK_END: base = (long)f->e.length; break;
    default: return -KX_EINVAL;
    }
    np = base + off;
    if (np < 0 || np > (long)f->e.length) return -KX_EINVAL;
    f->pos = (uint32_t)np;
    return np;
}

long kx_syscall(long n, long a, long b, long c)
{
    switch (n) {
    case KX_SYS_EXIT:  hal_applet_exit((int)a);
    case KX_SYS_READ:  return do_read(a, (void *)(intptr_t)b, c);
    case KX_SYS_WRITE: return do_write(a, (const char *)(intptr_t)b, c);
    case KX_SYS_OPEN:  return do_open((const char *)(intptr_t)a, b);
    case KX_SYS_CLOSE: {
        struct fd *f = getfd(a);
        if (!f) return -KX_EBADF;
        if (f->console) return 0;               /* std streams stay open */
        f->used = 0; return 0;
    }
    case KX_SYS_LSEEK: return do_lseek(a, b, c);
    case KX_SYS_BRK:
        if (a == 0) return (long)(intptr_t)(heap + brk_off);
        if ((uintptr_t)a < (uintptr_t)heap || (uintptr_t)a > (uintptr_t)heap + KX_HEAP_SIZE)
            return (long)(intptr_t)(heap + brk_off);  /* refuse: report old break */
        brk_off = (uint32_t)((uintptr_t)a - (uintptr_t)heap);
        return a;
    case KX_SYS_FSTAT: {
        struct fd *f = getfd(a);
        struct kx_stat *st = (struct kx_stat *)(intptr_t)b;
        if (!f) return -KX_EBADF;
        if (!user_ok(st, sizeof *st)) return -KX_EFAULT;
        st->size = f->console ? 0 : f->e.length;
        st->mode = f->console ? 020000u : 0100444u;
        return 0;
    }
    case KX_SYS_READDIR: {
        struct kxfs_entry e;
        struct kx_dirent *d = (struct kx_dirent *)(intptr_t)b;
        int r;
        if (a < 0) return -KX_EINVAL;
        if (!user_ok(d, sizeof *d)) return -KX_EFAULT;
        r = kxfs_get((unsigned)a, &e);
        if (r < 0) return r;
        memset(d, 0, sizeof *d);
        memcpy(d->name, e.name, KX_NAME_MAX);
        d->size = e.length;
        return 0;
    }
    default: return -KX_ENOSYS;
    }
}
