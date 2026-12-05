typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

extern "C" {
extern u8 target_021a2760[];
extern s32 target_021a2c48;
extern u8 target_02207820[];
s32 target_0200c3cc(void *p, int id);
void target_0203956c(void *self, int v, int z);
void target_02005ba4(void *p, int v);
void target_02037bd4(void *self, int a, int b, int c, int d);
void target_0200d814(void *p);
void target_0200d75c(void *p, int a, int b, int c, int d, int e);
void target_021eadfc(void *self);
void target_02011960(void *p, int a, int b);
void target_0200aa2c(void *p, s16 v);
void target_0200ea20(void *p, int on);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
struct Bits { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 3; };
struct Vec { u32 x, y; };
#define SETBIT0(p, m) (FLD(p, 0x2c, u8) = (FLD(p, 0x2c, u8) & ~1) | (m))
#define SAY(id) target_0203956c(self, target_0200c3cc(target_021a2760, (id)), 0)

extern "C" void ov018_021e68f0_usa_Function(u8 *self, int arg)
{
    u8 *a = self + 0x4b6c;
    u8 *b = self + 0x4e4c;
    u8 *c = self + 0x4cdc;
    u8 *p, *q, *r;
    int off;
    u32 m;
    s16 h;
    s16 kind;

    off = !FLD(a, 0x2c, Bits).b0;
    if (FLD(self, 0x4fdd, Bits).b4)
        return;
    if (!off && FLD(self, 0x26c2, s16) == 3) {
        SAY(0x130055);
        target_02005ba4(self + 0x2347c, 3);
        return;
    }
    if (arg != 0 && FLD(self, 0x2b774, s32) == 1 && target_021a2c48 == 4) {
        SAY(0x130056);
        target_02005ba4(self + 0x2347c, 3);
        return;
    }
    if (arg != 0)
        target_02037bd4(self, arg, 0, 1, 0);
    if (off) {
        if (arg != 0) {
            SAY(0x130000);
            target_02005ba4(self + 0x2347c, 8);
        }
    } else {
        h = (s16)(0x46 - FLD(self, 0x2b774, s32) * 13);
        target_0200d814(a + 0x24);
        target_0200d814(b + 0x24);
        target_0200d814(c + 0x24);
        target_0200d75c(a + 0x24, 0, -1, 0, 0, 4);
        target_0200d75c(a + 0x24, 8, -1, 0, h, 0);
        target_0200d75c(b + 0x24, 0, -1, 0, 0, 4);
        target_0200d75c(b + 0x24, 8, -1, 0, h, 0);
        target_0200d75c(c + 0x24, 0, -1, 0, 0, 4);
        target_0200d75c(c + 0x24, 8, -1, 0, h, 0);
        target_021eadfc(self);
        if (arg != 0)
            SAY(0x130059);
        target_02011960(self + 0x4cdc, 0, 0);
    }
    target_0200aa2c(self + 0x5084, 0x10a);
    target_0200aa2c(self + 0x51f4, (s16)(target_021a2c48 * 3 + 0x115));
    target_0200ea20(self + 0x4cdc, 1);

    m = off & 1;
    FLD(a, 0x20, u8) |= 0x80;
    SETBIT0(a, m);
    SETBIT0(b, m);
    SETBIT0(c, m);
    {
        Vec v = FLD(target_02207820, 0xf8, Vec);
        v.y -= 0x70;
        FLD(a, 0x5c, u32) = v.x;
        FLD(a, 0x60, u32) = v.y;
    }
    p = self + 0x359c;
    q = self + 0x370c;
    r = self + 0x387c;
    FLD(p, 0x20, u8) |= 0x80;
    FLD(q, 0x20, u8) |= 0x80;
    FLD(r, 0x20, u8) |= 0x80;
    kind = FLD(self, 0x26c2, s16);
    if (kind != 2 && kind != 3) {
        SETBIT0(p, m);
        SETBIT0(q, m);
        SETBIT0(r, m);
    }
}
