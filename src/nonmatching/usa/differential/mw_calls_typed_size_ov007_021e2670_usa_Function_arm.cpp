typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define VBASE(s) ((s) + (*(s32 **)(s))[-3])

extern "C" {
void target_02011960(u8 *, s32, s32);
void target_02034728(u8 *, s32);
void target_021e37d0(u8 *);
void target_021e28b0(u8 *, s32, s32, s32, s32);
void target_021e2a44(u8 *, s32, s32, s32);
void target_0200aa2c(u8 *, s32);
}

extern "C" void ov007_021e2670_usa_Function(u8 *s)
{
    u8 *T = s + 0x11000;
    if (T[0xc3c] != 0 && T[0xf64] == 0) {
        s32 t = W(T, 0xf30);
        if (t != 0) {
            W(T, 0xf30) = t - W(VBASE(s), 0x1c);
            target_02011960(s + 0xae3c, 0, 0);
            target_02011960(s + 0xafac, 0, 0);
            if (W(T, 0xf30) < 0) {
                W(T, 0xf30) = 0;
                target_02011960(s + 0xae3c, 0, 1);
                target_02011960(s + 0xafac, 0, 1);
            }
        } else {
            target_02034728(s + 0x11f14, W(VBASE(s), 0x1c));
        }
    }
    T = s + 0x11000;
    if (T[0xf2c] == 0)
        return;
    u8 *p = *(u8 **)(T + 0xfb0);
    s32 n = W(T, 0xf20);
    if (n >= (p[0x102] << 5)) {
        target_021e37d0(s);
        return;
    }
    s32 row = n / 32;
    s32 col = n % 32;
    u8 *base = p + 0x107 + row * 0x114 + col;
    for (s32 i = 0; i < 4; i++) {
        s32 c = (s8)base[i * 32];
        if (c != -1) {
            target_021e28b0(s, row, i + 0xb, i, c);
            target_02034728(s + 0x11f14, 0);
        }
    }
    for (s32 i = 0; i < 4; i++) {
        s32 c = (s8)base[0x80 + i * 32];
        if (c != -1) {
            target_021e2a44(s, row, 0xf, c);
            target_02034728(s + 0x11f14, 0);
        }
    }
    s32 q = col % 4;
    if (q == 0) {
        target_02011960(s + 0xae3c, 0, 1);
        target_02011960(s + 0xafac, 0, 1);
    }
    if (q != 0)
        return;
    for (s32 i = 0; i <= 0xf; i++) {
        u8 *o = s + 0xb43c + i * 0x170;
        if (*(s16 *)(o + 0x140) != 0x95)
            target_0200aa2c(o + 0xc8, 0x93);
    }
}
