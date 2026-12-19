/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define memcmp target_020a8d1c
#define MemCopyAsm target_020956d8
#define DC_InvalidateRange target_02093df0
#define WM_GetOtherElements target_0209ec90
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct IeEntry {
    u8 tag;
    u8 len;
    u8 pad[2];
    u8 *data;
};

struct IeList {
    u8 count;
    u8 pad[3];
    IeEntry entries[16];
};

extern "C" {
extern u8 *target_022557a4;
extern u8 target_0224ee48[];
extern u8 target_0224ee44[];
void DC_InvalidateRange(void *p, u32 size);
s32 memcmp(const void *a, const void *b, u32 n);
void MemCopyAsm(const void *src, void *dst, u32 n);
void WM_GetOtherElements(IeList *out, u8 *bss);
}

#define SLOT(base, i) ((base) + (i) * 0x2a)

extern "C" void ov030_0223c3ac_usa_Function(u8 *param)
{
    struct { u8 *base; IeList list; } fr;
    u8 *base;
    s32 i;

    base = target_022557a4 + 0x1300;
    DC_InvalidateRange(target_022557a4 + 0xf00, 0x400);
    for (i = 0; i < *(u16 *)(param + 0xe); i++) {
        u8 *bss = *(u8 **)(param + 0x10 + i * 4);
        u8 *slot;
        s32 k;

        if (bss[0xc] == 0 || *(u16 *)(bss + 0x3c) != 0) {
            continue;
        }
        for (k = 0; k < 0x14; k++) {
            if (memcmp(bss + 4, SLOT(base, k) + 0x20, 6) == 0) {
                break;
            }
        }
        if (k == 0x14) {
            for (k = 0; k < 0x14; k++) {
                if (memcmp(SLOT(base, k) + 0x20, target_0224ee48, 6) == 0) {
                    break;
                }
            }
            if (k == 0x14) {
                return;
            }
        }
        slot = SLOT(base, k);
        MemCopyAsm(bss + 4, slot + 0x20, 6);
        MemCopyAsm(bss + 0xc, slot, 0x20);
        *(u16 *)(slot + 0x26) = *(u16 *)(param + 0x50 + i * 2);
        if ((*(u16 *)(bss + 0x2c) & 0x10) == 0) {
            slot[0x28] = 0;
        } else {
            s32 n;
            s32 j;
            slot[0x28] = 1;
            WM_GetOtherElements(&fr.list, bss);
            n = fr.list.count;
            for (j = 0; j < n; j++) {
                IeEntry *e = &fr.list.entries[j];
                if (e->tag == 0x30) {
                    slot[0x28] = 2;
                    break;
                }
                if (e->tag == 0xdd && e->len >= 4) {
                    if (memcmp(e->data, target_0224ee44, 4) == 0) {
                        slot[0x28] = 2;
                        break;
                    }
                }
            }
        }
    }
}
