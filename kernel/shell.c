#include <string.h>
#include "kx_sys.h"
#include "kx_exe.h"
#include "kx_hal.h"
#include "kx_errno.h"
#include "kernel.h"

static void puts_(const char *s) { while (*s) hal_console_putc(*s++); }

/* Returns the number of tokens; line is modified in place. */
int kx_tokenize(char *line, char **argv, int max)
{
    int n = 0;
    while (*line && n < max - 1) {
        while (*line == ' ' || *line == '\t') line++;
        if (!*line) break;
        argv[n++] = line;
        while (*line && *line != ' ' && *line != '\t') line++;
        if (*line) *line++ = 0;
    }
    argv[n] = 0;
    return n;
}

static int readline(char *buf, int max)
{
    int n = 0, c;
    for (;;) {
        c = hal_console_getc();
        if (c < 0) return n ? n : -1;
        if (c == '\r') c = '\n';
        if (c == '\n') break;
        if (n < max - 1) buf[n++] = (char)c;
    }
    buf[n] = 0;
    return n;
}

void kx_shell(void)
{
    char line[KX_LINE_MAX], *argv[KX_ARGV_MAX];
    for (;;) {
        int argc, r;
        puts_("kx> ");
        if (readline(line, sizeof line) < 0) { puts_("\n"); return; }
        argc = kx_tokenize(line, argv, KX_ARGV_MAX);
        if (argc == 0) continue;
        if (strcmp(argv[0], "exit") == 0) return;
        /* Every other command is an applet inside the multicall binary. */
        r = kx_exec(KX_MULTICALL, argc, argv);
        if (r < 0) {
            puts_("kx: cannot run "); puts_(KX_MULTICALL); puts_("\n");
        }
    }
}
