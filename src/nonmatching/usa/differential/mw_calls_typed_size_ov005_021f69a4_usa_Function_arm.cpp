typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

struct Two { u8 a; u8 b; };

extern "C" u8 *target_021a2b90;
extern "C" u8 target_021a2760[];
extern "C" u8 target_02204fa0[];
extern "C" u8 target_020c94f4[];

extern "C" void target_02201bec(u8 *p, s32 a, s32 b);
extern "C" void *target_0200c3cc(void *o, u32 id);
extern "C" void target_021fc71c(u8 *p, void *r, s32 b);
extern "C" void target_0220193c(u8 *p);
extern "C" void target_0220185c(u8 *p, s32 a, s32 b, s32 c);
extern "C" void target_021fa784(u8 *p, s32 a);
extern "C" void target_02093e28(void *p, u32 n);
extern "C" void target_0209205c(void);
extern "C" void target_020920a4(void *p, u32 a, u32 n);
extern "C" void target_02092110(void);
extern "C" void target_020086d8(s32 ch, void *src, u32 dst, u32 n);
extern "C" void target_020084d0(s32 ch, u32 dst, u32 n);
extern "C" u32 target_02037360(u32 x);
extern "C" void target_0208b5ac(void *o, s32 x, s32 y, s32 d, void *s, void **out, Two c);
extern "C" void target_01ff87cc(void *p, s32 a, s32 b);
extern "C" void target_021f46a4(u8 *p);
extern "C" void target_02202574(u8 *p);
extern "C" void target_0200ea20(void *p, s32 a);

typedef void (*VFn)(void *, s32);

extern "C" void ov005_021f69a4_usa_Function(u8 *p, s32 a, s32 b, s32 c)
{
    s32 both;
    if (c != 0)
        return;
    both = 0;
    if (a != 0 && b != 0)
        both = 1;
    if (a != 0) {
        target_02201bec(p, 1, 1);
        target_021fc71c(p, target_0200c3cc(target_021a2760, 0x70023), 0);
        target_0220193c(p);
        *(u32 *)(p + 0x28dcc) = *(u32 *)(target_02204fa0 + 0x568);
        *(u32 *)(p + 0x28dd0) = *(u32 *)(target_02204fa0 + 0x56c);
        target_0220185c(p, 0xf, 1, 0);
        target_0220185c(p, 0xf, 1, 1);
        target_021fa784(p, 0x13);
    }
    if (both) {
        u8 *base = p + 0x39fb4;
        u8 *text = base + 0x1000;
        void *out;
        s32 i, col, row;
        for (i = 0; i < 6; i++)
            text[0x1f3 - i] = 0;
        target_02093e28(base, 0x11f4);
        target_0209205c();
        target_020920a4(base + 0xe00, 0, 0x200);
        target_02092110();
        for (i = 0; i < 8; i++) {
            u32 dst = (i << 9) + 0x13000;
            target_020086d8(0x18, base, dst, 0x1c0);
            target_020084d0(0x18, dst + 0x1c0, 0x40);
            base += 0x1c0;
        }
        ((VFn *)(*(u8 **)(p + 0x28c14)))[1](p + 0x28c00, 0);
        out = 0;
        col = 0x5c;
        row = 0x23;
        for (i = 0; i < 9 && text != 0; i++) {
            u32 r;
            Two t;
            if (i == 3)
                col = 0x20;
            r = target_02037360(*(u32 *)(p + 0x28c1c));
            t.a = (u8)r;
            t.b = (u8)(r >> 8);
            target_0208b5ac(p + 0x28c18, col, row, 1, text, &out, t);
            text = (u8 *)out;
            row += 0xb;
        }
        target_01ff87cc(p + 0x28bd8, 0x16, 0x20);
        {
            u16 h = *(u16 *)(p + 0x18628);
            u32 v = (*(s32 *)(target_021a2b90 + 0xf88) + 1) * 5 + 0x1c5;
            *(u16 *)(p + 0x18628) = (h & 0xfc00) | (v & 0x3ff);
        }
        *(s32 *)(target_020c94f4 + 0xc8) = -0x20;
        *(s32 *)(target_020c94f4 + 0xd0) = 0;
    }
    if (a != 0) {
        target_021f46a4(p);
        target_02202574(p);
        target_0200ea20(p + 0x1827c, 1);
    }
}
