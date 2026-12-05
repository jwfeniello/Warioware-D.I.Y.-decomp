typedef unsigned char u8; typedef unsigned int u32;
extern "C" {
void target_02037bd4(void *, int, int, int, int);
void target_021e5c04(void *, int);
void target_021e647c(void *, int, int);
void target_0202c010(void *);
extern u32 target_021a2cc4;
extern u32 target_020bfc00[];
extern u8 target_021ef7c0[];
extern u8 target_021a2d24[];
}
#define B(o) ((u8 *)self + (o))
#define W32(o) (*(u32 *)B(o))
#define T(o) (*(u32 *)(target_021ef7c0 + (o)))
#define DIFFERS(x, y, tx, ty) ((x) != (tx) || ((y) != (ty) && (x) != 0))

extern "C" void ov002_021e381c_usa_Function(void *self, int arg)
{
    target_021a2cc4 = 0;
    target_02037bd4(self, arg, 0, 1, 0);
    target_021e5c04(self, 0);
    target_021e647c(self, 3, 0);
    W32(0x2dc7c) = 0x2000;
    W32(0x90c0) = target_020bfc00[0]; W32(0x90c4) = target_020bfc00[1];
    W32(0x69b0) = target_020bfc00[0]; W32(0x69b4) = target_020bfc00[1];
    W32(0x6a08) = target_020bfc00[0]; W32(0x6a0c) = target_020bfc00[1];
    u32 x = W32(0x6bf8), y = W32(0x6bfc);
    if (!DIFFERS(x, y, T(0x1a8), T(0x1ac) - 0x70)) {
        target_0202c010(target_021a2d24);
        W32(0x6bf8) = T(0x308);
        W32(0x6bfc) = T(0x30c) - 0x70;
        return;
    }
    x = W32(0x6bf8); y = W32(0x6bfc);
    if (!DIFFERS(x, y, T(0x300), T(0x304) - 0x70)) {
        W32(0x6bf8) = T(0x2f8);
        W32(0x6bfc) = T(0x2fc) - 0x70;
    }
}
