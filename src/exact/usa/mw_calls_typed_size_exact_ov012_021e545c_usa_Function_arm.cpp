/* WarioWare D.I.Y. USA ov012 021e545c: scene setup (hand written). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Pair { s32 a; s32 b; };
union Vec { struct { s32 x, y; } p; };


struct Scene {
    u8 pad_27e4[0x27e4 - 0x0];
    u8 f_27e4[4];
    u8 pad_285c[0x285c - 0x27e8];
    u8 f_285c[4];
    u8 pad_920c[0x920c - 0x2860];
    u8 f_920c[4];
    u8 pad_937c[0x937c - 0x9210];
    u8 f_937c[4];
    u8 pad_94ec[0x94ec - 0x9380];
    u8 f_94ec[4];
    u8 pad_cca4[0xcca4 - 0x94f0];
    u8 f_cca4[4];
    u8 pad_cd58[0xcd58 - 0xcca8];
    Vec f_cd58;
    u8 pad_d05c[0xd05c - 0xcd60];
    u8 f_d05c[4];
    u8 pad_d110[0xd110 - 0xd060];
    Vec f_d110;
    u8 pad_d6f4[0xd6f4 - 0xd118];
    u8 f_d6f4[4];
    u8 pad_1dbb4[0x1dbb4 - 0xd6f8];
    u8 f_1dbb4[4];
    u8 pad_1e414[0x1e414 - 0x1dbb8];
    u8 f_1e414[4];
    u8 pad_29ea0[0x29ea0 - 0x1e418];
    s32 f_29ea0;
    u8 f_29ea4[4];
};

extern "C" {
void target_021e3f2c(...);
void target_02037518(...);
void target_021e7014(...);
void target_021e7318(...);
s32 target_0203135c(...);
void target_021e87d4(...);
void target_021e8460(...);
void target_021e896c(...);
void target_021e8c5c(...);
void target_021e914c(...);
void target_021e9280(...);
void target_0200274c();
void target_0200136c(void *);
s32 target_02001304(void *, s32);
void target_02089fc4(void *, s32);
s32 target_020315e4(...);
void target_02039bd8(void *, void *, s32, s32, s32, s32);
void target_021e9884(...);
void target_0200ee2c(void *, s32);
void target_0200ef44(void *, s32, s32);
void target_0200f388(void *, s32, s32, s32, Pair);
void target_0200ea20(void *, s32);
void target_02012198(...);
void target_02005ba4(...);
s32 target_0200c3cc(...);
void target_020388fc(...);
void target_02038514(void *, Pair, Pair);
void target_0200604c(...);
s32 target_02039dbc(...);
void target_02005f30(...);

extern void *target_021cb850;
extern s32 target_021a2ca8;
extern u8 target_021ef320[];
extern u8 target_021ef328[];
extern u8 target_021ecd00[];
extern Pair target_020bfc00;
extern u8 target_021a2b66;
extern u8 target_021a2760[];
extern u8 target_020ca010[];

void ov012_021e545c_usa_Function(Scene *self)
{
    void **gp;
    target_021e3f2c(self);
    target_02037518(self->f_920c);
    target_021e7014(self);
    target_021e7318(self);
    gp = &target_021cb850;
    target_021e87d4(self, target_0203135c(*gp));
    target_021e8460(self);
    target_021e896c(self, target_021a2ca8 - 1, 0);
    target_021e8c5c(self);
    target_021e914c(self);
    target_021e9280(self, 0);
    if (self->f_29ea0 != 0) {
        target_0200274c();
        self->f_29ea0 = 0;
    }
    target_0200136c(target_021ef320);
    self->f_29ea0 = target_02001304(target_021ef328, 0);
    target_02089fc4(self->f_29ea4, self->f_29ea0);
    target_02039bd8(self->f_1dbb4, self->f_29ea4, target_020315e4(*gp), 0, 1, 1);
    target_021e9884(self);

    { Vec v; v.p.x = ((Vec *)(target_021ecd00 + 0x2c8))->p.x; v.p.y = ((Vec *)(target_021ecd00 + 0x2c8))->p.y - 0x70; self->f_cd58 = v; }
    { Vec v; v.p.x = ((Vec *)(target_021ecd00 + 0xc8))->p.x; v.p.y = ((Vec *)(target_021ecd00 + 0xc8))->p.y - 0x70; self->f_d110 = v; }
    target_0200ee2c(self->f_cca4, 0);
    target_0200ee2c(self->f_d05c, 0);
    target_0200ef44(self->f_d6f4, 0, 0);
    target_0200f388(self->f_d6f4, 0x48, 8, 0, target_020bfc00);
    target_0200ee2c(self->f_d6f4, 1);
    target_0200ea20(self->f_94ec, target_021a2b66 == 0 ? 1 : 0);
    target_0200ea20(self->f_937c, target_021a2b66 == 0 ? 1 : 0);
    target_02012198(self->f_1e414, 1, 0x10, 1, 1);
    target_02005ba4(self->f_285c, 0x23);
    {
        s32 r = target_0200c3cc(target_021a2760, target_021a2ca8 != 0 ? 0xa0004 : 0xa0003);
        target_020388fc(self, self->f_27e4, r, 0x260, 1, 0xb, 0xc, 0x14);
    }
    target_02038514(self, target_020bfc00, target_020bfc00);
    target_0200604c(target_020ca010, 0x16);
    if (target_02039dbc() != 0)
        target_02005f30(target_020ca010, 0x161);
}
}
