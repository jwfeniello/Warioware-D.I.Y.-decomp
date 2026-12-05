typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

extern "C" {
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_01ffe200[];
extern u8 target_02207820[];
void *target_020b6384(void *p, void *from, void *to, int a);
void target_02011960(void *p, int a, int b);
u32 target_01ff8090(void *rng, int lo, int hi);
void target_0200ea20(void *p, int on);
void target_0200d814(void *p);
void target_0200d75c(void *p, int a, int b, int c, int d, int e);
void target_0200d78c(void *p, int a, int b, int c, int d, int e, int f);
void target_0200d7bc(void *p, int a, int b, int c, int d, int e, int f, int g);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define CUR(self, extra) FLD((u8 *)(FLD(self, 0x8268, s32) + FLD(self, 0x826c, s32) * 0x114 + FLD(self, 0x8270, s32)), 0x111, u8)

extern "C" void ov018_021df614_usa_Function(u8 *self, void *obj)
{
    s32 r, cur, q;
    s16 x, y, base, s5, s6, s8;
    u8 *w, *o;

    if (obj != 0)
        obj = target_020b6384(obj, target_020c0544, target_020c0588, -1);
    target_02011960(obj, 1, 0);

    if (FLD(self, 0x8270, s32) != 4) {
        FLD(self, 0x20, u8) |= 0x80;
        do {
            FLD(self, 0x8275, u8) = target_01ff8090(target_01ffe200, 0, 0x2f);
            r = FLD(self, 0x8275, u8);
            cur = CUR(self, 0);
        } while (r % 8 == cur % 8 || (r >> 3) == (cur >> 3));
        q = r >> 3;
        s8 = FLD(self + (6 - q) * 0x170, 0x46c, s16);
        base = FLD(self, 0x5c6, s16);
        s5 = (s16)(base + 0x74);
        s6 = (s16)(base + 0x75);
        w = self + 0xe68 + 0x24;
        target_0200d814(w);
        target_0200d75c(w, 0, s5, -0x14, 0, 1);
        target_0200d75c(w, 0x1e, s6, s8, 0, 1);
        target_0200d75c(w, 0x23, s6, s8, -2, 1);
        target_0200d75c(w, 0x25, s6, s8, 4, 1);
        target_0200d75c(w, 0x29, s6, s8, 4, 1);
        target_0200d75c(w, 0x2b, s6, s8, -2, 1);
        target_0200d75c(w, 0x32, s5, s8, 0, 1);
        target_0200d78c(w, 0x50, -1, 0x114, 0, 1, 0);

        r = FLD(self, 0x8275, u8);
        o = self + 0x458 + (r % 8 + 10) * 0x170;
        y = (s16)(FLD(o, 0x16, s16) + 0x14);
        base = FLD(self, 0x5c6, s16);
        x = FLD(o, 0x14, s16);
        w = self + 0x3af8;
        target_0200d814(w + 0x24);
        target_0200d75c(w + 0x24, 0, (s16)(base + 0x76), (s16)(x - 0x30), 0xd0, 0);
        target_0200d7bc(w + 0x24, 0x1e, (s16)(base + 0x76), (s16)(x - 0x30), 0xd0, 5, 9, 0x4f);
        target_0200d78c(w + 0x24, 0x3c, (s16)(base + 0x77), x, y, 0, 9);
        target_0200d75c(w + 0x24, 0x50, (s16)(base + 0x78), x, y, 3);
        target_0200d78c(w + 0x24, 0x6e, -1, (s16)(x + 0x30), 0xd0, 0, 8);
        FLD(w, 0xa4, u32) = FLD(target_02207820, 0x418, u32);
        FLD(w, 0xa8, u32) = FLD(target_02207820, 0x41c, u32);
        target_0200ea20(self + 0x3988, 0);
    } else {
        FLD(self, 0x20, u8) |= 0x80;
        do {
            FLD(self, 0x8275, u8) = r = target_01ff8090(target_01ffe200, 0, 7);
            r &= 0xff;
        } while (r == CUR(self, 0));
        o = self + 0x3eb0 + (r % 8 + 1) * 0x170;
        y = (s16)(FLD(o, 0x16, s16) + 0x14);
        x = FLD(o, 0x14, s16);
        base = FLD(self, 0x5c6, s16);
        w = self + 0x7f60;
        target_0200d814(w + 0x24);
        target_0200d78c(w + 0x24, 0, (s16)(base + 0x76), (s16)(x - 0x30), 0xd0, 5, 1);
        target_0200d7bc(w + 0x24, 0x3c, (s16)(base + 0x77), x, y, 0, 9, 0x4f);
        target_0200d75c(w + 0x24, 0x50, (s16)(base + 0x78), x, y, 3);
        target_0200d78c(w + 0x24, 0x6e, -1, (s16)(x + 0x30), 0xd0, 0, 8);
        FLD(w, 0xa4, u32) = FLD(target_02207820, 0x2a0, u32);
        FLD(w, 0xa8, u32) = FLD(target_02207820, 0x2a4, u32);
        target_0200ea20(self + 0x7df0, 0);
    }
}
