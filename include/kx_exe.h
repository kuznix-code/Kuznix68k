#ifndef KX_EXE_H
#define KX_EXE_H
#include <stdint.h>
#include <stddef.h>
#include "kx_config.h"
/* Flat executable, all fields big-endian, 28-byte header followed by
 * text+data (contiguous). entry is an offset from the start of text. */
#define KX_EXE_MAGIC   "KX68"
#define KX_EXE_VERSION 1
#define KX_EXE_HDR_LEN 28
struct kx_exe {
    uint16_t version, flags;
    uint32_t entry, text_len, data_len, bss_len, stack_len;
};
/* Parse the 28-byte header in hdr; file_len is the full file length so the
 * body can be bounds-checked. Returns 0 or a negative KX_E* code. */
int  kx_exe_parse(const uint8_t *hdr, size_t hdr_len, size_t file_len, struct kx_exe *out);
/* Load the named file from the filesystem and run it; returns exit status
 * or a negative KX_E* code if it could not be started. */
int  kx_exec(const char *name, int argc, char **argv);
extern uint8_t kx_applet_region[KX_APPLET_SIZE];
#endif
