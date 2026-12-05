typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define F16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define FP(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern "C" void target_021ed9a0(void *);
extern "C" void target_021f5fec(void *);
extern "C" void target_021f6df4(void *, s32, s32);
extern "C" void target_021f38f0(void *);
extern "C" void target_021f3698(void *);
extern "C" void target_021f66a4(void *, s32);
extern "C" void *target_0200c3cc(void *, s32);
extern "C" void target_02038ca0(void *, void *, void *);
extern "C" void target_0200d3d8(void *);
extern "C" s32 target_021ed3c8(void *, s32);
extern "C" void target_02011960(void *, s32, s32);
extern "C" void target_021f6550(void *, s32);
extern "C" void target_0200ea20(void *, s32);
extern "C" s32 target_021f44b0(void *, s32);

extern "C" u8 target_021a2b75;
extern "C" u8 *target_021a2c1c;
extern "C" s32 target_021a2bfc;
extern "C" u8 target_021a2b6b;
extern "C" s32 target_021a2c08;
extern "C" s32 target_021a2bf8;
extern "C" u8 target_021cad24[];
extern "C" u8 *target_021a2c20;
extern "C" s32 target_021a2c48;
extern "C" s32 target_021a2c0c;
extern "C" s32 target_021a2bf4;
extern "C" u8 target_021a2b6a;
extern "C" u8 target_021a2b60;
extern "C" u8 target_021a5d24[];
extern "C" u8 target_021a5e24[];
extern "C" u8 target_021a2760[];
extern "C" u8 target_0220b5de[];

struct Big { u8 pad[0x1c5cc]; s32 mode; u8 pad2[0x1c9e4 - 0x1c5d0]; u8 flag; };
#define BIG(a) ((Big *)(a))
#define SPR(a, i) ((a) + 0xe66c + (i) * 0x170)

extern "C" void ov018_021ecf38_usa_Function(u8 *a)
{
    u8 *p;
    s32 n, val, i, found;
    s16 h;

    if (target_021a2b75 == 0)
        target_021a2bfc = 0;
    target_021a2b6b = 0;
    a[0x1c9e4] = 0;
    target_021a2c08 = 0;
    target_021a2bf8 = 0;
    if (target_021a2c1c == 0) {
        u8 *q = FP(target_021cad24, 0xb2c);
        target_021a2c20 = q;
        target_021a2c1c = q + 0x100;
    }
    if (target_021a2b75 != 0) {
        BIG(a)->mode = 5;
        target_021a2bf4 = 0;
        target_021a2c0c = target_021a2c48;
    }
    p = FP(a, 0x10);
    n = F32(p, 0x6c) - 1;
    if (n >= 0)
        val = F32(p + n * 4, 0x4c);
    else
        val = -1;
    if (val == 10) {
        BIG(a)->mode = 5;
        a[0x1c9e4] = 1;
        target_021a2bf4 = 0;
        target_021a2b6a = 6;
        target_021a2b60 = 0;
        target_021a2c20 = target_021a5d24;
        target_021a2c1c = target_021a5e24;
    }
    target_021ed9a0(a);
    target_021f5fec(a);
    target_021f6df4(a, 0, 1);
    target_021f38f0(a);
    target_021f3698(a);
    target_021f66a4(a, 0);
    if (target_021a2b75 != 0 || a[0x1c9e4] != 0) {
        target_021f66a4(a, 5);
        target_02038ca0(a, a + 0x24d8, target_0200c3cc(target_021a2760, 0x16000c));
        target_0200d3d8(a + 0xca8);
        target_021a2bf4 = 0;
        for (i = 0; i < target_021a2c1c[6]; i++) {
            if (target_021ed3c8(*(u8 *volatile *)&target_021a2c1c, i) != 0) {
                target_021a2bf4 = i;
                break;
            }
        }
        target_02011960(SPR(a, target_021a2bfc), 0, 0);
        target_021f6550(a, target_021a2bf4);
        target_021f6df4(a, target_021a2bf4, 1);
        target_0200ea20(a + 0xd174, 0);
        target_0200ea20(a + 0xd2e4, 0);
    }
    if (target_021a2b75 == 0)
        return;
    p = SPR(a, target_021a2bfc + 0x19);
    F16(p, 0x164) = (F16(p, 0x164) & ~0xf000) | 0x1000;
    p = SPR(a, target_021a2bfc + 0x19);
    F8(p, 0x20) |= 0x80;
    target_0200ea20(a + 0xc124, 1);
    target_0200ea20(a + 0xc1fc, 0);
    target_0200ea20(a + 0xc36c, 0);
    h = FS16(target_0220b5de, (target_021a2bfc + 0x19) << 6);
    val = target_021f44b0(a, target_021a2bfc);
    FS16(a, 0xc4f0) = h;
    FS16(a, 0xc4f2) = val;
    found = 0;
    target_021a2bf4 = 0;
    for (i = 0; i < target_021a2c1c[6]; i++) {
        if (i == target_021a2bfc)
            continue;
        if (target_021ed3c8(*(u8 *volatile *)&target_021a2c1c, i) != 0) {
            found = 1;
            target_021a2bf4 = i;
            break;
        }
    }
    target_02011960(a + 0xe66c, 0, 0);
    target_02011960(SPR(a, target_021a2bfc), 0, 0);
    target_021f6550(a, target_021a2bf4);
    target_021f6df4(a, target_021a2bf4, 1);
    if (found)
        return;
    target_0200ea20(a + 0xc724, 0);
    target_0200ea20(a + 0xdcf4, 0);
    target_0200ea20(a + 0x12e4c, 0);
    target_0200ea20(a + 0xda14, 0);
    target_0200ea20(a + 0xdb84, 0);
    target_0200ea20(a + 0x12cdc, 0);
    target_02011960(SPR(a, target_021a2bf4), 0, 0);
}
