typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32;
extern "C" {
void target_021e0f54(void *);
void target_02035678(void *);
void target_0200136c(void *);
u32 target_02001304(void *, int);
void target_02089fc4(void *, u32);
void target_0200c2e0(void *, int);
void target_01ff8540(void *, u32, int, int);
void target_02009380(void *, u32, int, int);
u32 target_0200b288(void *, void *, int);
u32 target_0200b360(void *, void *, int);
void target_02003b50(void *);
void target_02003e9c(void *);
int target_02007eb0(int);
void target_02007a58(void *, void *, int);
void target_021e1d7c(void *, int, int);
void target_01ff87cc(void *, int, int);
void target_0200aff0(int, void *, int, int);
void target_02009b20(void *);
void target_02009b8c(void *);
void target_02008ddc(void *, int, int);
void target_02008fac(void *, int, void *);
void target_020114b0(void *, void *, void *, int, void *, u32, u32, int, u32, u32);
void target_020118bc(void *, u32, u32, int);
void target_0200aa2c(void *, s16);
void target_0200a90c(void *);
void target_02010eb0(void *, void *);
void target_0200ea20(void *, int);
void target_0200604c(void *, int);
extern u8 target_021e3408[], target_021e3410[], target_021a2760[], target_021e3424[];
extern u32 target_021e2fec[], target_021e3158[];
extern u8 target_021e3430[], target_021e3438[], target_021e3440[], target_021e344c[];
extern u8 target_020c94f4[], target_021a0a6c[], target_021e3458[], target_021e3464[];
extern u8 target_021a0ad0[], target_021a0b20[], target_021e2a20[], target_021e2110[], target_021e1ea8[], target_020ca010[];
}
#define B(o) ((u8 *)self + (o))
#define W32(o) (*(u32 *)B(o))
#define H16(o) (*(u16 *)B(o))
#define G(o) (*(u32 *)(target_020c94f4 + (o)))
#define SETMODE(o, v) H16(o) = (u16)((H16(o) & ~0xc00) | (v))

extern "C" void ov000_021e08b8_usa_Function(void *self)
{
    target_021e0f54(self);
    target_02035678(self);
    target_0200136c(target_021e3408);
    W32(0x2bdc) = target_02001304(target_021e3410, 0);
    target_02089fc4(B(0x2be0), W32(0x2bdc));
    target_0200c2e0(target_021a2760, 0x3c);
    target_0200136c(target_021e3424);
    for (int i = 0; i < 0x19; i++) target_01ff8540(B(0x24e8) + i * 0x28, target_021e2fec[i], 0, 1);
    for (int i = 0; i < 0x27; i++) target_02009380(B(0x28d0) + i * 0x14, target_021e3158[i], 0, 0);
    W32(0x24c8) = target_0200b288(B(0x24d0), target_021e3430, 0);
    W32(0x24cc) = target_0200b360(B(0x24d4), target_021e3438, 0);
    W32(0x24d8) = target_0200b288(B(0x24e0), target_021e3440, 0);
    W32(0x24dc) = target_0200b360(B(0x24e4), target_021e344c, 0);
    target_02003b50(target_020c94f4);
    G(0x130) = 0; G(0x138) = 0x11; G(0x194) = 0; G(0x190) = 2; G(0x198) = 2; G(0x18c) = 3;
    G(0x13c) = 2; G(0x14c) = 0; G(0x15c) = 0; G(0x178) = 1; G(0x148) = 1; G(0x158) = 5;
    G(0x170) = 3; G(0x188) = 7; G(4) = 0; G(0x10) = 0x11; G(0x68) = 2; G(0x70) = 1;
    G(0x6c) = 2; G(0x64) = 3; G(0x14) = 2; G(0x24) = 0; G(0x34) = 0; G(0x4c) = 0;
    G(0x20) = 1; G(0x30) = 6; G(0x48) = 3; G(0x60) = 5;
    target_02003e9c(target_020c94f4);
    target_02007a58(target_021a0a6c + target_02007eb0(0x18) * 0xc, target_021e3458, 0);
    target_02007a58(target_021a0a6c + target_02007eb0(0x28) * 0xc, target_021e3458, 0);
    target_021e1d7c(self, 0x14, 0);
    target_021e1d7c(self, 0x24, 0);
    target_01ff87cc(B(0x24e8), 0x34, 0);
    target_0200aff0(0x10, target_021e3464, 0, 1);
    target_0200aff0(0x20, target_021e3464, 0, 1);
    target_02009b20(target_021a0ad0);
    target_02009b8c(target_021a0ad0);
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x10] = 1;
    target_02008ddc(target_021a0b20, 2, 0);
    target_02008ddc(target_021a0ad0, 2, 0);
    target_02008fac(target_021a0b20, 0, B(0x28d0));
    target_02008fac(target_021a0ad0, 0, B(0x28e4));
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x24] = 1;
    void *p38 = self ? B(0x38) : 0;
    W32(0x91f8) = (u32)p38;
    H16(0x91b4) = 0x80; H16(0x91b6) = 0x60; H16(0x91ba) = 0x80; H16(0x91bc) = 0x60;
    u32 wx = *(u32 *)(target_021e2a20 + 8);
    u32 wy = *(u32 *)(target_021e2a20 + 0xc) - 0x70;
    W32(0x920c) = wx;
    W32(0x9210) = wy;
    target_020114b0(B(0x2be8), B(0x2cc0), target_021e2110, 0x24, p38, W32(0x24d0), W32(0x24d4), 0, wx, wy);
    for (int i = 0; i < 0x20; i++) {
        int off = i * 0x170;
        u8 *sb = B(0x6158) + off;
        target_020118bc(sb, W32(0x24d0), W32(0x24d4), 0);
        target_0200aa2c(sb + 0xc8, (s16)(i % 9 + 3));
        *(u16 *)(B(0x62c4) + off) = 0x18;
        *(s16 *)(B(0x616c) + off) = -0x20;
        *(s16 *)(B(0x616e) + off) = -0x20;
        sb[0xdf] = (sb[0xdf] & ~1) | 1;
        target_0200a90c(sb + 0xc8);
        target_02010eb0(B(0x6080), sb);
    }
    p38 = self ? B(0x38) : 0;
    target_020114b0(B(0x8f58), B(0x9030), target_021e1ea8, 1, p38, W32(0x24e0), W32(0x24e4), 0, wx, wy);
    target_02010eb0(B(0x38), B(0x2be8));
    target_02010eb0(B(0x38), B(0x6080));
    target_02010eb0(B(0x38), B(0x8f58));
    target_02010eb0(B(0x38), B(0x91a0));
    target_02010eb0(B(0x38), B(0x9644));
    target_02010eb0(B(0x38), B(0x9720));
    target_02010eb0(B(0x38), B(0x9268));
    for (int i = 0; i < 0x24; i++) target_0200ea20(B(0x2cc0) + i * 0x170, 0);
    target_0200ea20(B(0x6080), 0);
    target_0200ea20(B(0x8f58), 0);
    SETMODE(0x2e24, 0xc00);
    SETMODE(0x57d4, 0x800);
    SETMODE(0x54f4, 0x800);
    SETMODE(0x5944, 0x800);
    SETMODE(0x5ab4, 0x800);
    SETMODE(0x5c24, 0x800);
    *B(0x910f) = (*B(0x910f) & ~1) | 1;
    target_0200a90c(B(0x90f8));
    H16(0x9658) = 0x80; H16(0x965a) = 0xb4;
    target_0200ea20(B(0x9644), 0);
    H16(0x9734) = 0x80; H16(0x9736) = 0xa0;
    target_0200ea20(B(0x9720), 0);
    W32(0x92c0) = (u32)(self ? B(0x38) : 0);
    *B(0x9289) = (*B(0x9289) & ~1) | 1;
    W32(0x9800) = 0;
    W32(0x9810) = 0;
    target_0200604c(target_020ca010, 0x3d);
}
