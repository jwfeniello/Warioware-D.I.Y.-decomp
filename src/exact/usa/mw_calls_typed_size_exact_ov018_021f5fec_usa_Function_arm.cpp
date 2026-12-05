typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" s32 target_021f7928(void *);
extern "C" void target_020346e8(void *, s32);
extern "C" s32 target_021f78e4(void *);
extern "C" s32 target_021f78a0(void *);
extern "C" void target_021f374c(void *);
extern "C" s32 target_021f44b0(void *, s32);
extern "C" void target_021f6f18(void *);
extern "C" void target_0200aa2c(void *, s32);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_021f5ba0(void *, s32);

extern "C" u8 target_020c94f4[];
extern "C" u8 target_021fef9c[];
extern "C" u8 *target_021a2c1c;
extern "C" u8 target_021a2b75;
extern "C" s32 target_021a2c0c;

extern "C" void ov018_021f5fec_usa_Function(u8 *a)
{
    s32 r, j, i, c, idx;
    u8 *o;

    if (target_021f7928(a) != 0) F32(a, 0x1c5cc) = 5; else F32(a, 0x1c5cc) = 0;
    target_020346e8(a + 0x1c5e4, 0);
    F32(a, 0x1c5e8) = target_021f78e4(a);
    r = target_021f78a0(a);
    F32(a, 0x1c5ec) = r == -1 ? 0x78 : r * 10 + 0x3c;
    F32(a, 0x1c600) = F32(a, 0x1c5f8);
    target_021f374c(a);
    F32(a, 0x20a4c) = 0;
    F32(a, 0x20a50) = 0;
    F32(a, 0x20a54) = 0;
    F32(a, 0x20a58) = 1;
    F32(a, 0x20a5c) = 2;
    F32(a, 0x20a60) = 0x20;
    F32(target_020c94f4, 0x1f4) = -0x20;
    FS16(a, 0x13140) = 0;
    FS16(a, 0x12e60) = 9;
    FS16(a, 0x12e62) = target_021f44b0(a, 0);
    target_021f6f18(a);
    for (j = 0; j < 0xb; j++) {
        for (i = 0; i < 5; i++) {
            idx = i * 0xb + j;
            c = F8(a + j + i * 0xc0, 0x1c620);
            if (c != 0) {
                o = a + 0x13204 + idx * 0x170;
                target_0200aa2c(o + 0xc8, (s16)(c + FS16(target_021fef9c, i * 2)));
                target_0200ea20(o, 1);
            } else {
                target_0200ea20(a + 0x13204 + idx * 0x170, 0);
            }
            FS16(a + idx * 0x170, 0x13218) = j * 0x18 + (F32(a, 0x1c9e0) >> 12);
            FS16(a + idx * 0x170, 0x1321a) = i * 0x14 + 0x46;
        }
    }
    FS16(a, 0xd748) = target_021a2c1c[2] * 0xc0 + 0x20;
    FS16(a, 0xda28) = 0x20;
    FS16(a, 0xda2a) = 0x33;
    F8(a, 0xdaf2) = 2;
    FS16(a, 0xdb98) = 0x20;
    FS16(a, 0xdb9a) = 0x33;
    F8(a, 0xdc62) = 2;
    FS16(a, 0xdd08) = 0x1f;
    if (target_021a2b75 != 0)
        FS16(a, 0xdd0a) = target_021a2c0c * 0x14 + 0x46;
    else if (F8(a, 0x1c5d0) == 0 || F8(a, 0x1c5d2) == 0)
        FS16(a, 0xdd0a) = 0x6e;
    else
        FS16(a, 0xdd0a) = F32(a, 0x209ec) * 0x14 + 0x46;
    for (i = 0; i < 5; i++)
        target_0200ea20(a + 0xce94 + (i + 0xb) * 0x170, 0);
    target_0200ea20(a + 0xd8a4, 0);
    FS16(a, 0x18128) = 0x20;
    FS16(a, 0x18408) = 0x22;
    target_0200aa2c(a + 0x184bc, 0xb2);
    F8(a, 0x181f2) = 1;
    F8(a, 0x184d2) = 1;
    FS16(a, 0x18298) = 0xe0;
    FS16(a, 0x18578) = 0xe2;
    target_0200aa2c(a + 0x1862c, 0xb4);
    F8(a, 0x18362) = 1;
    F8(a, 0x18642) = 1;
    target_021f5ba0(a, 0);
}
