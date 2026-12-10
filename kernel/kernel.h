#ifndef KERNEL_H
#define KERNEL_H
void kx_shell(void);
int  kx_tokenize(char *line, char **argv, int max);
int  kx_boot(void);  /* mount, banner, shell; returns when shell exits */
#endif
