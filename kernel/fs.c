#include <string.h>
#include "kx_fs.h"
#include "kx_hal.h"
#include "kx_errno.h"

static unsigned file_count;
static uint32_t image_size;

static uint32_t be32(const uint8_t *p){return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];}
static uint16_t be16(const uint8_t *p){return (uint16_t)((p[0]<<8)|p[1]);}

int kxfs_mount(void)
{
    uint8_t h[KXFS_HDR_LEN];
    int r = hal_storage_read(0, h, sizeof h);
    if (r < 0) return r;
    if (memcmp(h, KXFS_MAGIC, 4) != 0) return -KX_EINVAL;
    if (be16(h + 4) != KXFS_VERSION) return -KX_EINVAL;
    file_count = be16(h + 6);
    image_size = be32(h + 12);
    if (file_count > KXFS_MAX_FILES) return -KX_EINVAL;
    if (image_size < KXFS_HDR_LEN + file_count * KXFS_ENT_LEN) return -KX_EINVAL;
    return 0;
}

unsigned kxfs_count(void) { return file_count; }

int kxfs_get(unsigned i, struct kxfs_entry *e)
{
    uint8_t b[KXFS_ENT_LEN];
    int r;
    if (i >= file_count) return -KX_ENOENT;
    r = hal_storage_read(KXFS_HDR_LEN + i * KXFS_ENT_LEN, b, sizeof b);
    if (r < 0) return r;
    memcpy(e->name, b, KX_NAME_MAX);
    e->name[KX_NAME_MAX] = 0;
    e->offset = be32(b + 24);
    e->length = be32(b + 28);
    /* bounds-check against the image so a corrupt table cannot escape it */
    if (e->offset > image_size || e->length > image_size - e->offset) return -KX_EIO;
    return 0;
}

int kxfs_find(const char *name, struct kxfs_entry *e)
{
    unsigned i;
    for (i = 0; i < file_count; i++) {
        int r = kxfs_get(i, e);
        if (r < 0) return r;
        if (strcmp(e->name, name) == 0) return 0;
    }
    return -KX_ENOENT;
}

int kxfs_read(const struct kxfs_entry *e, uint32_t pos, void *buf, uint32_t len)
{
    int r;
    if (pos >= e->length) return 0;
    if (len > e->length - pos) len = e->length - pos;
    r = hal_storage_read(e->offset + pos, buf, len);
    return r < 0 ? r : (int)len;
}
