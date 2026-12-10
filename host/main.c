#include <stdio.h>
#include "kernel.h"
int hal_host_open_image(const char *path);
int main(int argc, char **argv)
{
    if (argc != 2) { fprintf(stderr, "usage: %s image.kxfs\n", argv[0]); return 2; }
    if (hal_host_open_image(argv[1]) != 0) { perror(argv[1]); return 1; }
    return kx_boot();
}
