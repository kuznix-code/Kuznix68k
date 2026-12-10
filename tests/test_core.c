/* Host-side unit tests: syscall layer, exe validation, filesystem. */
#include <stdio.h>
#include <string.h>
#include "kx_sys.h"
#include "kx_exe.h"
#include "kx_fs.h"
#include "kx_errno.h"
#include "kernel.h"
#include "kx.h"

int hal_host_open_image(const char *path);
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static void be32(uint8_t *p, uint32_t v){p[0]=v>>24;p[1]=v>>16;p[2]=v>>8;p[3]=v;}

static void test_exe(void)
{
    uint8_t h[KX_EXE_HDR_LEN + 8];
    struct kx_exe x;
    memset(h, 0, sizeof h);
    memcpy(h, "KX68", 4); h[5] = 1;
    be32(h + 12, 4); be32(h + 16, 4);          /* text 4, data 4 */
    be32(h + 24, 256);
    CHECK(kx_exe_parse(h, KX_EXE_HDR_LEN, sizeof h, &x) == 0);
    CHECK(kx_exe_parse(h, KX_EXE_HDR_LEN, KX_EXE_HDR_LEN, &x) == -KX_ENOEXEC); /* body missing */
    h[0] = 'Z';
    CHECK(kx_exe_parse(h, KX_EXE_HDR_LEN, sizeof h, &x) == -KX_ENOEXEC);
    h[0] = 'K';
    be32(h + 8, 4);                             /* entry outside text */
    CHECK(kx_exe_parse(h, KX_EXE_HDR_LEN, sizeof h, &x) == -KX_ENOEXEC);
    be32(h + 8, 0); be32(h + 20, 0xFFFFFFF0u);  /* hostile bss must not wrap */
    CHECK(kx_exe_parse(h, KX_EXE_HDR_LEN, sizeof h, &x) == -KX_ENOMEM);
    be32(h + 20, 0); be32(h + 12, 0xFFFFFFFFu); be32(h + 16, 0xFFFFFFFFu);
    CHECK(kx_exe_parse(h, KX_EXE_HDR_LEN, sizeof h, &x) == -KX_ENOMEM);
}

static void test_syscalls(void)
{
    char buf[16];
    struct kx_stat st;
    struct kx_dirent d;
    long fd, a, b;

    kx_sys_reset();
    CHECK(kx_syscall(9999, 0, 0, 0) == -KX_ENOSYS);
    CHECK(kx_write(1, NULL, 4) == -KX_EFAULT);
    CHECK(kx_write(1, "x", -1) == -KX_EINVAL);
    CHECK(kx_write(42, "x", 1) == -KX_EBADF);
    CHECK(kx_write(0, "x", 1) == -KX_EBADF);       /* stdin is not writable */
    CHECK(kx_read(1, buf, 1) == -KX_EBADF);
    CHECK(kx_open("nope", KX_O_RDONLY) == -KX_ENOENT);
    CHECK(kx_open("motd.txt", 1) == -KX_EROFS);    /* read-only FS */
    CHECK(kx_open("0123456789012345678901234567890", 0) == -KX_ENOENT);

    fd = kx_open("motd.txt", KX_O_RDONLY);
    CHECK(fd >= 3);
    CHECK(kx_write((int)fd, "x", 1) == -KX_EBADF);
    CHECK(kx_fstat((int)fd, &st) == 0 && st.size > 4);
    CHECK(kx_read((int)fd, buf, 4) == 4 && memcmp(buf, "Welc", 4) == 0);
    CHECK(kx_lseek((int)fd, 0, KX_SEEK_SET) == 0);
    CHECK(kx_lseek((int)fd, -1, KX_SEEK_SET) == -KX_EINVAL);
    CHECK(kx_lseek((int)fd, 0, KX_SEEK_END) == (long)st.size);
    CHECK(kx_read((int)fd, buf, 4) == 0);          /* at EOF */
    CHECK(kx_lseek(1, 0, KX_SEEK_SET) == -KX_ESPIPE);
    CHECK(kx_close((int)fd) == 0);
    CHECK(kx_close((int)fd) == -KX_EBADF);

    CHECK(kx_readdir(0, &d) == 0 && d.name[0] != 0);
    CHECK(kx_readdir(999, &d) == -KX_ENOENT);
    CHECK(kx_readdir(-1, &d) == -KX_EINVAL);

    a = kx_sys(KX_SYS_BRK, 0, 0, 0);
    CHECK(a != 0);
    CHECK(kx_sys(KX_SYS_BRK, a + 100, 0, 0) == a + 100);
    CHECK(kx_sys(KX_SYS_BRK, a + KX_HEAP_SIZE + 1, 0, 0) == a + 100); /* refused */
    b = kx_sys(KX_SYS_BRK, 0, 0, 0);
    CHECK(b == a + 100);

    for (fd = 0; fd < KX_MAX_FDS; fd++) { /* descriptor exhaustion */
        long r = kx_open("motd.txt", KX_O_RDONLY);
        if (r < 0) { CHECK(r == -KX_EMFILE); break; }
    }
    kx_sys_reset();
}

int main(int argc, char **argv)
{
    if (argc != 2 || hal_host_open_image(argv[1]) != 0) { puts("usage: test_core image"); return 2; }
    CHECK(kxfs_mount() == 0);
    test_exe();
    test_syscalls();
    { char l[] = "  echo  a\tb  "; char *v[KX_ARGV_MAX];
      CHECK(kx_tokenize(l, v, KX_ARGV_MAX) == 3 && !strcmp(v[0], "echo") && !strcmp(v[2], "b")); }
    if (fails) { printf("%d failure(s)\n", fails); return 1; }
    puts("test_core: all passed");
    return 0;
}
