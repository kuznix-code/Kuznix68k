#include <string.h>
#include "kx_exe.h"
#include "kx_fs.h"
#include "kx_hal.h"
#include "kx_errno.h"

uint8_t kx_applet_region[KX_APPLET_SIZE];

static uint32_t be32(const uint8_t *p){return ((uint32_t)p[0]<<24)|((uint32_t)p[1]<<16)|((uint32_t)p[2]<<8)|p[3];}
static uint16_t be16(const uint8_t *p){return (uint16_t)((p[0]<<8)|p[1]);}

int kx_exe_parse(const uint8_t *b, size_t hdr_len, size_t file_len, struct kx_exe *o)
{
    uint64_t body, total;
    if (hdr_len < KX_EXE_HDR_LEN || file_len < KX_EXE_HDR_LEN) return -KX_ENOEXEC;
    if (memcmp(b, KX_EXE_MAGIC, 4) != 0) return -KX_ENOEXEC;
    o->version = be16(b + 4);
    o->flags = be16(b + 6);
    o->entry = be32(b + 8);
    o->text_len = be32(b + 12);
    o->data_len = be32(b + 16);
    o->bss_len = be32(b + 20);
    o->stack_len = be32(b + 24);
    if (o->version != KX_EXE_VERSION || o->flags != 0) return -KX_ENOEXEC;
    /* 64-bit sums so hostile lengths cannot wrap */
    body = (uint64_t)o->text_len + o->data_len;
    total = body + o->bss_len + o->stack_len;
    if (o->text_len == 0 || o->entry >= o->text_len) return -KX_ENOEXEC;
    if (total > KX_APPLET_SIZE) return -KX_ENOMEM;
    if ((uint64_t)file_len < KX_EXE_HDR_LEN + body) return -KX_ENOEXEC;
    return 0;
}

int kx_exec(const char *name, int argc, char **argv)
{
    struct kxfs_entry e;
    struct kx_exe x;
    uint8_t hdr[KX_EXE_HDR_LEN];
    uint32_t body;
    int r;

    r = kxfs_find(name, &e);
    if (r < 0) return r;
    r = kxfs_read(&e, 0, hdr, sizeof hdr);
    if (r < 0) return r;
    r = kx_exe_parse(hdr, (size_t)r, e.length, &x);
    if (r < 0) return r;
    body = x.text_len + x.data_len;
    r = kxfs_read(&e, KX_EXE_HDR_LEN, kx_applet_region, body);
    if (r < 0) return r;
    if ((uint32_t)r != body) return -KX_EIO;
    memset(kx_applet_region + body, 0, KX_APPLET_SIZE - body); /* bss + stack */
    return hal_exec(kx_applet_region + x.entry, argc, argv);
}
