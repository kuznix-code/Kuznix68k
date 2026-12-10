#include "kx.h"
#include "kxbox.h"

static int a_hello(int argc, char **argv) { (void)argc; (void)argv; kx_puts("Hello, world!"); return 0; }

static int a_echo(int argc, char **argv)
{
    int i;
    for (i = 1; i < argc; i++) {
        if (i > 1) kx_write(1, " ", 1);
        kx_write(1, argv[i], (long)kx_strlen(argv[i]));
    }
    kx_write(1, "\n", 1);
    return 0;
}

static int a_cat(int argc, char **argv)
{
    char buf[128];
    int i, rc = 0;
    if (argc < 2) { kx_puts("cat: missing file"); return 1; }
    for (i = 1; i < argc; i++) {
        long fd = kx_open(argv[i], KX_O_RDONLY), n;
        if (fd < 0) {
            kx_write(2, "cat: cannot open ", 17);
            kx_write(2, argv[i], (long)kx_strlen(argv[i]));
            kx_write(2, "\n", 1);
            rc = 1; continue;
        }
        while ((n = kx_read((int)fd, buf, sizeof buf)) > 0) kx_write(1, buf, n);
        kx_close((int)fd);
    }
    return rc;
}

static int a_ls(int argc, char **argv)
{
    struct kx_dirent d;
    int i;
    (void)argc; (void)argv;
    for (i = 0; kx_readdir(i, &d) == 0; i++) {
        long len = (long)kx_strlen(d.name);
        kx_write(1, d.name, len);
        for (; len < KX_NAME_MAX; len++) kx_write(1, " ", 1);
        kx_write(1, " ", 1);
        kx_putu(d.size);
        kx_write(1, "\n", 1);
    }
    return 0;
}

static int a_help(int argc, char **argv)
{
    (void)argc; (void)argv;
    kx_puts("applets: hello echo cat ls help");
    kx_puts("shell:   exit");
    return 0;
}

struct applet { const char *name; int (*fn)(int, char **); };
static const struct applet applets[] = {
    { "hello", a_hello }, { "echo", a_echo }, { "cat", a_cat },
    { "ls", a_ls }, { "help", a_help },
};

int kxbox_main(int argc, char **argv)
{
    unsigned i;
    if (argc < 1) return 127;
    for (i = 0; i < sizeof applets / sizeof applets[0]; i++)
        if (kx_strcmp(argv[0], applets[i].name) == 0)
            return applets[i].fn(argc, argv);
    kx_write(2, "kxbox: applet not found: ", 25);
    kx_write(2, argv[0], (long)kx_strlen(argv[0]));
    kx_write(2, "\n", 1);
    return 127;
}
