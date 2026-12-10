#ifndef KX_CONFIG_H
#define KX_CONFIG_H
#define KX_VERSION       "0.1.0"
#define KX_APPLET_SIZE   16384u  /* image + bss + stack, planning budget */
#define KX_HEAP_SIZE     8192u   /* bounded applet heap (brk) */
#define KX_MAX_FDS       8
#define KX_NAME_MAX      24
#define KX_LINE_MAX      80
#define KX_ARGV_MAX      8
#define KX_MULTICALL     "kxbox" /* single multicall executable in the FS */
#endif
