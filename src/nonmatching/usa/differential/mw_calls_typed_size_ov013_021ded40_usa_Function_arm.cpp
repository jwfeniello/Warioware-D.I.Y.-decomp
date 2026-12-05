/* WarioWare D.I.Y. USA ov013 021ded40: per-frame update (hand written). */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;

typedef void (*VFn)(void *, s32);

#define P(o) ((u8 *)self + (o))
#define W(o) (*(s32 *)P(o))
#define VBASE_ARG() (*(s32 *)(P(*(s32 *)(*(u8 **)self - 0xc)) + 0x1c))

extern "C" {
void target_02038cf0(...);
void target_02034728(...);
void target_021e1d4c(...);
void target_021e1e60(...);
void target_021e177c(...);
void target_021e1890(...);
void target_02011960(...);
void target_0200d814(...);
void target_0200d730(...);
void target_020346e8(...);
void target_0200aa2c(...);
void target_02038d04(...);
void target_02038d8c(...);
void target_02039d4c(...);

extern u8 *target_021cb850;

void ov013_021ded40_usa_Function(void *self)
{
    s32 i, row;
    target_02038cf0(self);
    if (*P(0x18628) != 0) {
        target_02034728(P(0x1862c), VBASE_ARG());
        target_021e1d4c(self);
        target_021e1e60(self);
    }
    if (*P(0x18644) != 0) {
        u8 *g = target_021cb850;
        s32 v = W(0x18638);
        s32 n = g[0x102];
        s32 flag = 0;
        row = v / 32;
        if (n == 0)
            n = 1;
        if (v < n * 32) {
            u8 *sb = g + 0x107 + row * 0x114 + v % 32;
            for (i = 0; i < 4; i++) {
                s32 c = (s8)sb[i * 32];
                if (c != -1) {
                    target_021e177c(self, row, i + 0xb, i, c);
                    flag = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                s32 c = (s8)sb[i * 32 + 0x80];
                if (c != -1) {
                    target_021e1890(self, row, 0xf, c);
                    flag = 1;
                }
            }
        }
        if (flag) {
            s32 m = target_021cb850[0x100] != 0 ? 3 : 0;
            target_02011960(P(0x6d10), 0, m + 2);
            target_0200d814(P(0x6d34));
            target_0200d730(P(0x6d34), 0, -1);
            target_0200d730(P(0x6d34), 9, (s16)(m + 0x4d));
            target_02034728(P(0x1862c), 0);
        }
        if (W(0x18638) >= n * 32)
            target_020346e8(P(0x1862c), 0);
    }
    row = W(0x18638) / 32;
    for (i = 0; i < 0x18; i++) {
        u8 *e = P(0x30c8) + i * 0x170;
        int sel = (u16)(s16)(*(s16 *)(e + 0x140) - 0x63) <= 1;
        if (i == row) {
            target_02011960(P(0x7a40) + i * 0x170, 0, 1);
            target_0200aa2c(e + 0xc8, sel ? 0x64 : 0x62);
        } else {
            target_02011960(P(0x7a40) + i * 0x170, 0, 0);
            target_0200aa2c(e + 0xc8, sel ? 0x63 : 0x61);
        }
    }
    {
        u8 *obj = P(0x38);
        ((VFn)(*(void ***)obj)[3])(obj, VBASE_ARG());
    }
    target_02038d04(self);
    target_02038d8c(self);
    if (W(0xc670) == 0)
        target_02039d4c(self, 1);
}
}
