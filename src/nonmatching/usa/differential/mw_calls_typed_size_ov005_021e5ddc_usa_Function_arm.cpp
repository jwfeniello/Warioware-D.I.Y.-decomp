typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

struct Pair { u32 a; u32 b; };

extern "C" u8 target_021a2760[];
extern "C" u8 target_02205fa0[];
extern "C" Pair target_020bfc00;
extern "C" Pair target_02206000;

extern "C" void target_02201bec(u8 *p, s32 a, s32 b);
extern "C" void *target_0200c3cc(void *o, u32 id);
extern "C" void target_021fc71c(u8 *p, void *r, s32 b);
extern "C" void target_0220185c(u8 *p, s32 a, s32 b, s32 c);
extern "C" void target_021fce78(u8 *p, s32 a, s32 b, s32 c);
extern "C" void target_021fcbf4(u8 *p, s32 a, s32 b, u32 c, s32 d);
extern "C" void target_0200ea20(void *p, s32 a);
extern "C" void target_02202800(u8 *p, Pair s);
extern "C" void target_021fff34(u8 *p, s32 a, s32 b, Pair s);
extern "C" void target_021fc26c(u8 *p, Pair s);
extern "C" void target_021fa784(u8 *p, s32 a);
extern "C" void target_02201e48(u8 *p, s32 a, s32 b, s32 c);
extern "C" void target_02201cac(u8 *p, s32 a, s32 b);

#define U8(o) (*(u8 *)(p + (o)))
#define U32(o) (*(u32 *)(p + (o)))
#define GP(o) (*(Pair *)(target_02205fa0 + (o)))

extern "C" void ov005_021e5ddc_usa_Function(u8 *p, s32 a, s32 b, s32 c)
{
    if (c != 0)
        return;
    if (a != 0) {
        target_02201bec(p, 1, 0);
        target_021fc71c(p, target_0200c3cc(target_021a2760, U8(0x25aa) ? 0x7000d : 0x7000e), 0);
        target_0220185c(p, 2, 0, b);
        if (b != 0) {
            target_0220185c(p, 1, 1, b);
            target_0220185c(p, U8(0x25aa) ? 3 : 4, 1, b);
        }
        U32(0x28d5c) = GP(0x78).a;
        U32(0x28d60) = GP(0x78).b;
        {
            u32 ta = GP(0x70).a;
            u32 tb = GP(0x70).b;
            s32 idx = U8(0x25aa) ? 3 : 4;
            U32(idx * 8 + 0x28d54) = ta;
            U32(idx * 8 + 0x28d58) = tb;
        }
        U32(0x25c8) = 0;
        target_021fce78(p, 0, 0, 0);
        if (U8(0x25a9) == 0)
            target_021fcbf4(p, 0, U8(0x25aa), U32(0x25c8), -1);
        U8(0x25a9) = 0;
        U8(0x28d2c) = 1;
        U32(0x28d30) = 0;
        U8(0x264c) &= ~0x80;
        if (b != 0) {
            target_0200ea20(p + 0x10474, 1);
            target_02202800(p, target_020bfc00);
        }
        target_021fff34(p, 1, 1, GP(0x68));
        target_021fc26c(p, target_02206000);
    } else if (b == 0) {
        target_021fa784(p, 3);
        target_0200ea20(p + 0x191f4, 0);
        target_02201e48(p, 0, 1, 0);
        target_0200ea20(p + 0x45b4, 0);
        target_0200ea20(p + 0x10474, 0);
        target_02201cac(p, 0, 1);
        target_0220185c(p, 3, 0, 1);
        target_0220185c(p, 4, 0, 1);
        target_02202800(p, target_020bfc00);
    }
}
