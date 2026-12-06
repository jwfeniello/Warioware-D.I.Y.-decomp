// NAME: mw_calls_typed_size_ov018_021defe8_usa_Function_arm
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
#define MODE4(self) (S->mode == 4)
#define SEL(self, a, b) (S->mode != 4 ? (self) + (b) : (self) + (a))
struct VObj { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(int); };
struct Parent { int entry; };
typedef void (Parent::*Cb)(u8 *);
struct Self {
    u8 pad0[0x58];
    Parent *obj;
    u8 pad1[0x38c - 0x5c];
    s32 f38c;
    u8 pad2[0x8268 - 0x390];
    u8 *tbl;
    s32 row;
    s32 mode;
    u8 v;
    u8 pad3[3];
    s32 f8278;
    Cb cb;
};
struct Arg { u8 pad[0x14]; s16 x; s16 y; u8 pad2[0xbc-0x18]; u8 bc; };
struct Bits { u8 lo : 3; u8 hi : 5; };
struct Flags { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1; };

extern "C" void ov018_021defe8_usa_Function(u8 *self, u8 *arg)
{
    u8 *d;
    int v;
    u8 *c;
    u8 *e;
    s16 sb;
    u8 *w;
    u8 *a;
    s16 sa;
    u8 *b;

    Self *S = (Self *)self;
    Arg *A = (Arg *)arg;
    v = S->v / 8;
    if ((S->tbl + S->row * 0x114 + S->mode)[0x111] == (v = A->bc + v * 8))
        return;
    S->v = v;

    if (S->cb != 0 && S->obj != 0) {
        (S->obj->*S->cb)(arg);
    }

    {
        s16 x = A->x, y = A->y;
        w = SEL(self, 0x7b10, 0x36a8);
        if (((Flags *)(w + 0x20))->b3) {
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
    ((VObj *)a)->f3(0x1000);

    target_0200d814(b + 0x24);
    target_0200d75c(b + 0x24, 0, -1, 0, 0, 4);
    target_0200d7bc(b + 0x24, 1, -1, 0, 0, 4, 1, 0x4c);
    target_0200d75c(b + 0x24, 8, -1, -0x17, 0, 0);
    target_0200d75c(b + 0x24, 0xc, -1, -0x17, 0, 2);
    target_0200d7bc(b + 0x24, 0x14, -1, -0x17, 0x33, 0, 1, 0x4d);
    target_0200d75c(b + 0x24, 0x16, -1, -0x17, 0x30, 0);

    {
        s32 k;
        s16 f = FLD(c, 0x16e, s16);
        if (S->mode != 4) k = 0x64; else k = 0x6a;
        target_0200aa2c(c + 0xc8, (s16)(k + f));
    }

    target_0200d814(d + 0x24);
    target_0200d730(d + 0x24, 0, -1);
    {
        s32 k;
        s16 f = FLD(d, 0x16e, s16);
        if (S->mode != 4) k = 0x66; else k = 0x6c;
        target_0200d730(d + 0x24, 0x11, (s16)(k + f));
    }

    target_0200d814(e + 0x24);
    target_0200d730(e + 0x24, 0, -1);
    target_0200d730(e + 0x24, 0x19, (s16)(FLD(d, 0x16e, s16) + 0x68));

    if (MODE4(self)) target_021def24(self);
    S->f8278 = 0;
    S->f38c = -0x1e000;
}
