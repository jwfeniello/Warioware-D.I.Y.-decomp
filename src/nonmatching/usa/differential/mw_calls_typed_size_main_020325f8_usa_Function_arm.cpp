typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

#define AT(type, base, off) (*(type *)((u8 *)(base) + (off)))

extern "C" {
extern u8 target_021a0ba8[];
extern u8 target_021a1b70[];
u32 target_020310dc(u32 a, u32 b, u32 c, u32 d);
void target_02032c98(void *out, s32 x, s32 y, u32 a, u32 s0, u32 s1, u32 attr, u32 shape, u32 s4, u32 tile,
                     u32 pal, u32 s7);
void target_020892c4(void *list, void *oam, u32 a);
}

#define MAKE(buf, x, y, shape, tile) \
    target_02032c98(buf, x, y, AT(u16, self, 0xd4), 0, 0, attr, shape, 0, tile, AT(u16, self, 0xd8), 0)
#define SUBMIT(buf) target_020892c4(target_021a0ba8 + off, buf, AT(u8, self, 0x18))

extern "C" void main_020325f8_usa_Function(u8 *self) {
    u32 oam[4][2];
    s32 half, x, y, off;
    u32 tile, attr;
    u8 f102, f103;

    if (AT(u8, self, 0xcc) == 0) {
        return;
    }
    if (((AT(u8, self, 0x20) >> 3) & 1) == 0) {
        return;
    }
    if ((AT(u8, self, 0x40) & 1) == 0 || AT(u32, self, 0xc8) == 0) {
        return;
    }
    half = (s32)((AT(u32, self, 0x114) + 1) << 4) / 2;
    x = (s16)(AT(s16, self, 0x10) - half + AT(s16, self, 0xfc));
    y = (s16)(AT(s16, self, 0x12) - half + AT(s16, self, 0xfe));
    off = ((AT(u32, self, 0xd0) & 0x10) ? 0 : 1) * 0x30;
    if (x < -0x40 || x >= 0x100 || y < -0x40 || y >= 0xc0) {
        return;
    }
    tile = AT(u16, self, 0xd6) +
           target_020310dc(AT(u32, self, 0xc8), AT(u32, self, 0xe0), AT(u32, self, 0xe4), AT(u32, self, 0xe8));
    f102 = AT(u8, self, 0x102);
    f103 = AT(u8, self, 0x103);
    attr = 0;
    if (f102) {
        attr |= 0x10000000;
    }
    if (f103) {
        attr |= 0x20000000;
    }
    switch (AT(u32, self, 0x114)) {
    case 0:
        MAKE(oam[0], x, y, 0x40000000, tile);
        SUBMIT(oam[0]);
        AT(u32, target_021a1b70, 0xb98) += 1;
        break;
    case 1:
        MAKE(oam[0], x, y, 0x80000000, tile);
        SUBMIT(oam[0]);
        AT(u32, target_021a1b70, 0xb98) += 1;
        break;
    case 2:
        if (f102 && f103) {
            MAKE(oam[0], x + 16, y + 16, 0x80000000, tile);
            MAKE(oam[1], x, y + 16, 0x80008000, tile + 4);
            MAKE(oam[2], x + 16, y, 0x80004000, tile + 6);
            MAKE(oam[3], x, y, 0x40000000, tile + 8);
        } else if (f102) {
            MAKE(oam[0], x + 16, y, 0x80000000, tile);
            MAKE(oam[1], x, y, 0x80008000, tile + 4);
            MAKE(oam[2], x + 16, y + 32, 0x80004000, tile + 6);
            MAKE(oam[3], x, y + 32, 0x40000000, tile + 8);
        } else if (f103) {
            MAKE(oam[0], x, y + 16, 0x80000000, tile);
            MAKE(oam[1], x + 32, y + 16, 0x80008000, tile + 4);
            MAKE(oam[2], x, y, 0x80004000, tile + 6);
            MAKE(oam[3], x + 32, y, 0x40000000, tile + 8);
        } else {
            MAKE(oam[0], x, y, 0x80000000, tile);
            MAKE(oam[1], x + 32, y, 0x80008000, tile + 4);
            MAKE(oam[2], x, y + 32, 0x80004000, tile + 6);
            MAKE(oam[3], x + 32, y + 32, 0x40000000, tile + 8);
        }
        SUBMIT(oam[0]);
        SUBMIT(oam[1]);
        SUBMIT(oam[2]);
        SUBMIT(oam[3]);
        AT(u32, target_021a1b70, 0xb98) += 4;
        break;
    case 3:
        MAKE(oam[0], x, y, 0xc0000000, tile);
        SUBMIT(oam[0]);
        AT(u32, target_021a1b70, 0xb98) += 1;
        break;
    }
}
