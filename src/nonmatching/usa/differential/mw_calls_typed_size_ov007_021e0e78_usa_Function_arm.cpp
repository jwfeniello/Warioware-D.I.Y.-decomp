typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define UH(p, o) (*(u16 *)((u8 *)(p) + (o)))

extern "C" {
u16 *target_020059b4(u8 *);
void target_02005ba4(u8 *, s32);
s32 target_0200aa84(u8 *);
void target_0208b0c4(u8 *, u32, s32, s32, s32);
void target_0203734c(u8 *, u8 *, u8 *, s32, s32);
void target_020175e4(u8 *, s32, s32, s32, s32, u8 *);
void target_0200ea20(u8 *, s32);
extern u8 target_020c97d8[];
extern u8 target_021a0a38[];
extern u8 target_021e5260[];
extern u8 target_021e5f02[];
extern u8 target_021e5f04[];
}

typedef void (*VFunc)(u8 *, s32);

extern "C" void ov007_021e0e78_usa_Function(u8 *s, u8 *w)
{
    u8 objA[24];
    u8 objB[16];
    if (W(s, 0x11930) != W(s, 0x1192c) || W(s, 0x11c38) != 0 || s[0x11c3c] != 0)
        return;
    s32 x = *target_020059b4(target_020c97d8);
    s32 y = target_020059b4(target_020c97d8)[1];
    if (x < 8 || x > 0xf0 || y < 0x50 || y > 0xa0)
        return;
    W(w, 0x74) = W(target_021e5260, 0x100);
    W(w, 0x78) = W(target_021e5260, 0x104) - 0x70;
    W(w, 0x5c) = W(target_021e5260, 0xf8);
    W(w, 0x60) = W(target_021e5260, 0xfc) - 0x70;
    s[0x19050] = 1;
    target_02005ba4(s + 0xf350, 0x32);
    W(s, 0x19044) = W(s, 0x1192c);
    W(s, 0x1903c) = 0;
    W(s, 0x19040) = 0;
    s[0x19048] = 0;
    W(s, 0x11f54) = x;
    W(s, 0x11f58) = y;
    s32 idx = W(s, 0x11940) + (w[0xbc] - 0x26);
    W(s, 0x11f6c) = H(target_021e5f02, (idx + 0x12 - W(s, 0x11940)) * 0x40);
    W(s, 0x11f70) = H(target_021e5f04, (idx + 0x12 - W(s, 0x11940)) * 0x40);
    H(s, 0x8fe0) = (s16)W(s, 0x11f6c);
    H(s, 0x8fe2) = (s16)W(s, 0x11f70);
    UH(s, 0x9130) = (UH(s, 0x9130) & ~0xf000) | 0x1000;
    H(s, 0x9150) = (s16)W(s, 0x11f6c);
    H(s, 0x9152) = (s16)W(s, 0x11f70);
    s32 a = W(s, idx * 8 + 0x11388);
    s32 b = W(s, idx * 8 + 0x1138c);
    s32 v = target_0200aa84(s + 0x9094);
    target_0208b0c4(objA, v * 0x80 + 0x6400000, 10, 2, 4);
    ((VFunc)(*(u8 ***)(objA + 0x14))[1])(objA, 0);
    target_0203734c(objB, objA, target_021a0a38, 0, 1);
    target_020175e4(objB, 0, 9, 1, 0x20a, s + 0xf3dc + a * 0x32a + b * 0x2d);
    H(s, 0x92c2) = H(w, 0x16);
    for (s32 i = 0x2b; i < 0x2e; i++)
        target_0200ea20(s + 0x51fc + i * 0x170, 1);
    W(s, 0x1195c) = idx;
    W(s, 0x11960) = -1;
}
