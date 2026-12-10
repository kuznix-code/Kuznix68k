#ifndef KX_FS_H
#define KX_FS_H
#include <stdint.h>
#include "kx_config.h"
/* KXFS: read-only. Big-endian. 16-byte header, 32-byte entries, then data.
 * header: "KXFS" u16 version u16 count u32 reserved u32 total_size
 * entry : char name[24] u32 offset u32 length  (offset from image start) */
#define KXFS_MAGIC "KXFS"
#define KXFS_VERSION 1
#define KXFS_HDR_LEN 16
#define KXFS_ENT_LEN 32
#define KXFS_MAX_FILES 64
struct kxfs_entry { char name[KX_NAME_MAX + 1]; uint32_t offset, length; };
int      kxfs_mount(void);                       /* 0 or -KX_E* */
unsigned kxfs_count(void);
int      kxfs_get(unsigned i, struct kxfs_entry *e);
int      kxfs_find(const char *name, struct kxfs_entry *e);
/* Reads up to len bytes at pos; returns bytes read or -KX_E*. */
int      kxfs_read(const struct kxfs_entry *e, uint32_t pos, void *buf, uint32_t len);
#endif
