typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

typedef void (*CbFn)(void *obj, void *arg);
typedef void (*VFn)(void *obj, int v);

extern "C" {
void target_0200f084(void *p, int x, int y, int c, int d);
void target_0200ef44(void *p, int x, int y);
void target_0200ea20(void *p, int on);
void target_0200aa2c(void *p, s16 v);
void target_021dee6c(void *self, void *p);
void target_0200d814(void *p);
void target_0200d75c(void *p, int a, int b, int c, int d, int e);
void target_0200d7bc(void *p, int a, int b, int c, int d, int e, int f, int g);
void target_0200d730(void *p, int a, int b);
void target_021def24(void *self);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define MODE4(self) (FLD(self, 0x8270, s32) == 4)
#define SEL(self, a, b) (MODE4(self) ? (self) + (a) : (self) + (b))

extern "C" void ov018_021defe8_usa_Function(u8 *self, u8 *arg)
{
    u8 *w, *a, *b, *c, *d, *e;
    u32 v;
    s16 sa, sb;

    v = FLD(arg, 0xbc, u8) + ((FLD(self, 0x8274, u8) >> 3) << 3);
    if (FLD((u8 *)(FLD(self, 0x8268, s32) + FLD(self, 0x826c, s32) * 0x114 + FLD(self, 0x8270, s32)), 0x111, u8) == v)
        return;
    FLD(self, 0x8274, u8) = v;

    if (FLD(self, 0x827c, s32) != 0 && FLD(self, 0x58, u8 *) != 0) {
        s32 adj = FLD(self, 0x8280, s32);
        u8 *obj = FLD(self, 0x58, u8 *) + (adj >> 1);
        CbFn fn;
        if (adj & 1)
            fn = *(CbFn *)(*(u8 **)obj + FLD(self, 0x827c, s32));
        else
            fn = FLD(self, 0x827c, CbFn);
        fn(obj, arg);
    }

    {
        s16 x = FLD(arg, 0x14, s16), y = FLD(arg, 0x16, s16);
        w = SEL(self, 0x7b10, 0x36a8);
        if ((FLD(w, 0x20, u8) >> 3) & 1) {
            target_0200f084(w, x, y, 8, 4);
        } else {
            target_0200ef44(w, x, y);
            target_0200ea20(w, 1);
        }
    }

    a = SEL(self, 0x4ba0, 0x1e38);
    b = SEL(self, 0x4d10, 0x1fa8);
    c = SEL(self, 0x4e80, 0x2118);
    d = SEL(self, 0x4ff0, 0x2288);
    e = SEL(self, 0x5160, 0x23f8);

    sa = FLD(a, 0x140, s16);
    sb = FLD(b, 0x140, s16);
    target_0200aa2c(a + 0xc8, sb);
    target_0200aa2c(b + 0xc8, sa);
    target_021dee6c(self, b);

    target_0200d814(a + 0x24);
    target_0200d75c(a + 0x24, 0, -1, 0, 0, 0);
    target_0200d75c(a + 0x24, 0x13, -1, 0, 3, 0);
    target_0200d75c(a + 0x24, 0x16, -1, 5, 0, 1);
    target_0200d75c(a + 0x24, 0x18, -1, 0xf, 0, 0);
    target_0200d75c(a + 0x24, 0x19, -1, 0xe0, 0, 0);
    target_0200d7bc(a + 0x24, 0x1b, -1, 0xad, 0, 1, 1, 0x4e);
    target_0200d75c(a + 0x24, 0x23, -1, 0xe0, 0, 0);
    (*(VFn *)(*(u8 **)a + 0xc))(a, 0x1000);

    target_0200d814(b + 0x24);
    target_0200d75c(b + 0x24, 0, -1, 0, 0, 4);
    target_0200d7bc(b + 0x24, 1, -1, 0, 0, 4, 1, 0x4c);
    target_0200d75c(b + 0x24, 8, -1, -0x17, 0, 0);
    target_0200d75c(b + 0x24, 0xc, -1, -0x17, 0, 2);
    target_0200d7bc(b + 0x24, 0x14, -1, -0x17, 0x33, 0, 1, 0x4d);
    target_0200d75c(b + 0x24, 0x16, -1, -0x17, 0x30, 0);

    target_0200aa2c(c + 0xc8, (s16)((MODE4(self) ? 0x6a : 0x64) + FLD(c, 0x16e, s16)));

    target_0200d814(d + 0x24);
    target_0200d730(d + 0x24, 0, -1);
    target_0200d730(d + 0x24, 0x11, (s16)((MODE4(self) ? 0x6c : 0x66) + FLD(d, 0x16e, s16)));

    target_0200d814(e + 0x24);
    target_0200d730(e + 0x24, 0, -1);
    target_0200d730(e + 0x24, 0x19, (s16)(FLD(d, 0x16e, s16) + 0x68));

    if (MODE4(self)) target_021def24(self);
    FLD(self, 0x8278, s32) = 0;
    FLD(self, 0x38c, s32) = -0x1e000;
}
