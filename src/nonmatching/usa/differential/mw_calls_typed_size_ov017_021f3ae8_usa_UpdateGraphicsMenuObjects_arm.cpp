typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern s32 target_021a2c94;
extern s32 target_021a2bcc;
extern s32 target_021a2c8c;
extern s32 target_021a2c88;
extern u8 *target_021cb850;
extern u32 target_02202600[];
extern u32 target_020bfc00[];
void target_0200ea20(void *obj, int visible);
int target_020310a4(u8 *a, s32 b, s32 c);
int target_02031458(u8 *a, s32 b, s32 c);
void target_0200aa2c(void *obj, s16 v);
void target_0200aa6c(void *obj, s16 v);
void target_0200e560(void *obj, s16 x, s16 y);
void target_0200f084(void *obj, s16 x, s16 y, int a, int b);
void target_0200ef44(void *obj, s16 x, s16 y);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define A8 FLD(self, 0x1cda8, u8)
#define A9 FLD(self, 0x1cda9, u8)
#define D90 FLD(self, 0x1cd90, s32)
#define SETMODE(p) (FLD(p, 0x164, u16) = (u16)((FLD(p, 0x164, u16) & ~0xc00) | 0x800))
#define CLRMODE(p) (FLD(p, 0x164, u16) = (u16)(FLD(p, 0x164, u16) & ~0xc00))
#define CURSOBJ() (target_021cb850 + 0xb104 + target_021a2bcc * 0x88)

extern "C" void ov017_021f3ae8_usa_UpdateGraphicsMenuObjects(u8 *self, int immediate)
{
    int i, n;
    s16 x, y;

    if (!(FLD(self, 0x1cd9c, u8) == 0 && target_021a2c94 == 1)) {
        target_0200ea20(self + 0xef20, 0);
        return;
    }
    target_0200ea20(self + 0xef20, 1);
    n = target_020310a4(target_021cb850, target_021a2bcc, target_021a2c8c);
    target_0200aa2c(self + 0x110e0, (s16)(n + 0xc5));
    FLD(self, 0x1110c, s32) = 0;
    target_0200ea20(self + 0x11018, A9 == 0);
    target_0200ea20(self + 0x11188, A8 != 0 && A9 == 0);

    n = target_02031458(target_021cb850, target_021a2bcc, target_021a2c8c);
    for (i = 0; i < 4; i++) {
        u8 *o = self + 0x10a58 + i * 0x170;
        target_0200ea20(o, A8 != 0 && A9 == 0);
        target_0200aa2c(o + 0xc8, (s16)(i < n ? i + 0x3b : i + 0x43));
    }
    for (i = 0; i < 4; i++) {
        u8 *o = self + 0x10498 + i * 0x170;
        int v;
        if (i == target_021a2c88) v = 0x8c;
        else if (i < n) v = 0x88;
        else v = 0x90;
        target_0200aa2c(o + 0xc8, (s16)(i + v));
        target_0200ea20(o, A8 == 0 && A9 == 0);
    }
    for (i = 0; i < 4; i++) {
        u8 *o = self + 0xfed8 + i * 0x170;
        if (A9 != 0) target_0200aa2c(o + 0xc8, (s16)(D90 + 0x72));
        else target_0200aa2c(o + 0xc8, (s16)(D90 + 0x76));
        target_0200aa6c(self + 0x11530, (s16)(D90 + 0x6d));
    }
    for (i = 0; i < 4; i++) {
        u8 *a = self + 0xf358 + i * 0x170;
        u8 *b = self + 0xf918 + i * 0x170;
        u8 *c = self + 0xfed8 + i * 0x170;
        CLRMODE(a);
        CLRMODE(b);
        CLRMODE(c);
        if (A8 == 0 && A9 == 0) {
            x = (s16)((i % 2) * 100 + 0x58);
            y = (s16)((i / 2) * 0x46 + 0x3d);
        } else if (A9 == 0) {
            x = 0x80;
            y = 0x60;
        } else {
            u8 *o = CURSOBJ();
            x = (s16)((s8)o[0x85] + 0x80);
            y = (s16)((s8)o[0x86] + 0x60);
            SETMODE(a);
            SETMODE(b);
            SETMODE(c);
        }
        if (immediate) target_0200e560(self + 0xeff8 + i * 0xd8, x, y);
        else target_0200f084(self + 0xeff8 + i * 0xd8, x, y, 8, 4);
        target_0200ea20(a, A9 == 0);
        target_0200ea20(b, 1);
    }
    for (i = n; i < 4; i++) {
        target_0200ea20(self + 0xf358 + i * 0x170, 0);
        target_0200ea20(self + 0xf918 + i * 0x170, 0);
        target_0200aa2c(self + 0xfed8 + i * 0x170 + 0xc8, (s16)(D90 + 0x7e));
    }

    target_0200ea20(self + 0x11468, !(A8 != 0 && A9 == 0));
    target_0200ea20(self + 0x112f8, A8 == 0 && A9 == 0);
    if (A9 != 0) {
        u8 *o = CURSOBJ();
        target_0200ef44(self + 0x11468, (s16)((s8)o[0x85] + 0x80), (s16)((s8)o[0x86] + 0x60));
        SETMODE(self + 0x115cc - 0x164);
    } else {
        s32 g = target_021a2c88;
        x = (s16)((g % 2) * 100 + 0x58);
        y = (s16)((g / 2) * 0x46 + 0x3d);
        if (immediate) target_0200ef44(self + 0x11468, x, y);
        else target_0200f084(self + 0x11468, x, y, 8, 4);
        FLD(self, 0x1130c, s16) = (s16)(x - (D90 + 1) * 8 - 0xc);
        FLD(self, 0x1130e, s16) = (s16)(y + 0x10);
        CLRMODE(self + 0x115cc - 0x164);
    }
    target_0200ea20(self + 0x11018, A8 != 0 && A9 == 0);
    target_0200ea20(self + 0x11188, A8 != 0 && A9 == 0);

    if (A8 == 0 && A9 == 0) {
        for (i = 0; i < 4; i++) target_0200ea20(self + 0xeff8 + i * 0xd8, 1);
        FLD(self, 0xef7c, u32) = target_020bfc00[0];
        FLD(self, 0xef80, u32) = target_020bfc00[1];
    } else if (FLD(self, 0xef7c, s32) == 0) {
        FLD(self, 0xef2c, s32) = -0x8000;
        FLD(self, 0xef7c, u32) = target_02202600[0xa8 / 4];
        FLD(self, 0xef80, u32) = target_02202600[0xac / 4] - 0x70;
    }
}
