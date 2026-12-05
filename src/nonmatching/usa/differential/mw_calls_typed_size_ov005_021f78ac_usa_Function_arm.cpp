typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long long u64;

struct Pair { u32 a; u32 b; };
struct Two { u8 a; u8 b; };

extern "C" u8 *target_021a2b90;
extern "C" s32 target_021a2bc8;
extern "C" s32 target_021a2b84;
extern "C" u8 target_021a2b65;
extern "C" u8 target_021a2760[];
extern "C" u8 target_021a2d5f[];
extern "C" u8 target_02204fa0[];
extern "C" void target_0200b8a0(void);

extern "C" void *target_020263b8(void);
extern "C" void target_021fb9c4(u8 *p);
extern "C" void target_0220185c(u8 *p, s32 a, s32 b, s32 c);
extern "C" void target_022025a8(u8 *p, s32 a);
extern "C" void target_02020b98(void *b);
extern "C" void target_021e0bbc(void *b);
extern "C" void target_020263f0(void *w, void *b, void *x, void *y, s32 e, s32 f);
extern "C" u8 target_02026428(void *w);
extern "C" void target_021f8284(u8 *p);
extern "C" void target_0200ea20(void *p, s32 a);
extern "C" void target_021fa520(u8 *p, s32 a);
extern "C" void target_021ffffc(u8 *p);
extern "C" void target_021fa784(u8 *p, s32 a);
extern "C" void target_021fa5b0(u8 *p, s32 a);
extern "C" void target_021febdc(u8 *p, Pair b, Pair a, s32 f);
extern "C" u64 target_020265c0(void *w);
extern "C" void target_0200c250(void *o, s32 a, void *s);
extern "C" void *target_0200c3cc(void *o, u32 id);
extern "C" void target_0200c084(void *o, void *s);
extern "C" Pair target_021f7e90(void *o, u32 v);
extern "C" void target_0200bea0(void *o, s32 x, s32 y, s32 d, u32 s, void (*fn)(void), s32 z);
extern "C" void target_020b68d0(void *b, s32 n);
extern "C" void target_021decc0(void *b, u32 lo, u32 hi);
extern "C" u32 target_02037360(u32 x);
extern "C" void target_0208b9cc(void *o, s32 x, s32 y, s32 d, void *s, void (*fn)(void), s32 z, Two t);
extern "C" void target_01ff87cc(void *p, s32 a, s32 b);
extern "C" void target_02026418(void *w);
extern "C" void target_021fecd8(u8 *p);
extern "C" void target_021fed1c(u8 *p);
extern "C" s32 target_021ff318(u8 *p, void *o, s32 a);
extern "C" void target_021f8304(u8 *p);
extern "C" void target_0200ac00(void *o);
extern "C" void target_02202574(u8 *p);
extern "C" void target_021f7ecc(u8 *p, void *o);

#define FA(o) (*(u32 *)(target_02204fa0 + (o)))

typedef void (*VFn1)(void *, s32);
typedef void (*VFn2)(void *, s32, s32, s32, s32, s32);

extern "C" void ov005_021f78ac_usa_Function(u8 *p, s32 a, s32 b, s32 c)
{
    void *w;
    if (c != 0)
        return;
    w = target_020263b8();
    if (a != 0) {
        u8 info[0x70];
        s8 digits[40];
        volatile u32 s[2];
        s8 tmp[4];
        Pair pb, pa;
        Pair q;
        Two t;
        u64 r;
        u32 lo, hi;
        s32 i;
        *(u32 *)(p + 0x28d50) = 8;
        target_021fb9c4(p);
        *(u32 *)(p + 0x28d5c) = FA(0x4e0);
        *(u32 *)(p + 0x28d60) = FA(0x4e4);
        target_0220185c(p, 1, 1, 0);
        target_0220185c(p, 2, 0, b);
        target_022025a8(p, 5);
        if (b != 0) {
            u8 *g;
            target_021a2bc8 = -1;
            target_021a2b84 = -1;
            target_02020b98(info);
            target_021e0bbc(info);
            g = target_021a2b90;
            target_020263f0(w, info, g + 0x1c, g + 0x8c, 0x32, 1);
            target_021a2b65 = target_02026428(w);
        } else {
            target_021f8284(p);
        }
        target_0200ea20(p + 0x31ec, 1);
        target_021fa520(p, 0);
        target_0200ea20(p + 0x32c4, 1);
        target_0200ea20(p + 0x3434, 1);
        target_021ffffc(p);
        if (b != 0)
            target_021fa784(p, 7);
        target_021fa5b0(p, 0);
        {
            pa.a = FA(0x4d0);
            pb.a = FA(0x4d8);
            pb.b = FA(0x4dc) - 0x70;
            pa.b = FA(0x4d4) - 0x70;
            target_021febdc(p, pb, pa, 1);
        }
        r = target_020265c0(w);
        lo = (u32)r;
        hi = (u32)(r >> 32);
        ((VFn1 *)(*(u8 **)(p + 0x28bc4)))[1](p + 0x28bb0, 2);
        if (r != 0) {
            for (i = 0; i < 3; i++)
                ((VFn2 *)(*(u8 **)(p + 0x28bc4)))[2](p + 0x28bb0, 0, i * 0x48, 0x18, 0x40, 0x10);
        }
        target_0200c250(p + 0x28cc8, 0, target_021a2d5f);
        target_0200c084(p + 0x28cc8, target_0200c3cc(target_021a2760, 0x700a1));
        {
            q = target_021f7e90(p + 0x28bc8, *(u32 *)(p + 0x28ccc));
            s[1] = q.b;
            s[0] = q.a;
        }
        target_0200bea0(p + 0x28bc8, 0x68, 0xf - (s32)s[1] / 2, 1, *(u32 *)(p + 0x28ccc), target_0200b8a0, 0);
        if (r != 0) {
            u8 *o6 = p + 0x3434;
            s32 x, y;
            target_020b68d0(tmp, 4);
            y = *(s16 *)(o6 + 0x16) - 0x34;
            x = *(s16 *)(o6 + 0x14) - 0x85;
            target_021decc0(digits, lo, hi);
            for (i = 0; i < 12; i++) {
                s32 j;
                u32 v;
                if (i % 4 == 0)
                    x += 8;
                for (j = 0; j < 3; j++)
                    tmp[j] = digits[i * 3 + j];
                v = target_02037360(*(u32 *)(p + 0x28bcc));
                t.a = (u8)v;
                t.b = (u8)(v >> 8);
                target_0208b9cc(p + 0x28bc8, x, y, 1, tmp, target_0200b8a0, 0, t);
                x += 0x10;
            }
        } else {
            target_0200bea0(p + 0x28bc8, 0x68, *(s16 *)(p + 0x344a) - 0x34, 1,
                            (u32)target_0200c3cc(target_021a2760, 0x700a0), target_0200b8a0, 0);
        }
        target_01ff87cc(p + 0x28b88, 0x27, 0x6fc0);
        p[0x3218] = (p[0x3218] & ~1) | 1;
    } else {
        if (b == 0) {
            target_02026418(w);
            target_0200ea20(p + 0x31ec, 0);
        }
        target_0220185c(p, 7, 0, 0);
        target_0220185c(p, 8, 0, 0);
        target_0220185c(p, 0xa, 0, 0);
        target_0220185c(p, 9, 0, 0);
        target_0220185c(p, 7, 0, 1);
        target_0220185c(p, 8, 0, 1);
        target_0220185c(p, 0xa, 0, 1);
        target_0220185c(p, 9, 0, 1);
    }
    target_0200ea20(p + 0x9a6c, a);
    target_0200ea20(p + 0xe324, a);
    target_021fecd8(p);
    target_021fed1c(p);
    if (a != 0) {
        s32 r4 = target_021a2b84;
        s32 r3 = target_021a2bc8;
        u8 *o;
        target_021a2b84 = -1;
        target_021a2bc8 = -1;
        if (r3 < 0)
            r3 = 0;
        o = p + 0xe3fc + r3 * 0x170;
        if (target_021ff318(p, o, 1) != 0)
            target_021f8304(p);
        target_0200ac00(o + 0xc8);
        if (b == 0 && r4 >= 0) {
            target_021a2b84 = -1;
            target_02202574(p);
            target_021f7ecc(p, p + 0x9b44 + r4 * 0x170);
        }
    }
}
