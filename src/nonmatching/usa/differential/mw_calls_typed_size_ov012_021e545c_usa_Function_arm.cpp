/* WarioWare D.I.Y. USA ov012 021e545c: scene setup (hand written). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Pair { s32 a; s32 b; };

#define P(o) ((u8 *)self + (o))
#define W(o) (*(s32 *)P(o))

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
void target_0200274c(...);
void target_0200136c(...);
s32 target_02001304(...);
void target_02089fc4(...);
s32 target_020315e4(...);
void target_02039bd8(...);
void target_021e9884(...);
void target_0200ee2c(...);
void target_0200ef44(...);
void target_0200f388(void *, s32, s32, s32, Pair);
void target_0200ea20(...);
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

void ov012_021e545c_usa_Function(void *self)
{
    s32 x, y;
    target_021e3f2c(self);
    target_02037518(P(0x920c));
    target_021e7014(self);
    target_021e7318(self);
    target_021e87d4(self, target_0203135c(target_021cb850));
    target_021e8460(self);
    target_021e896c(self, target_021a2ca8 - 1, 0);
    target_021e8c5c(self);
    target_021e914c(self);
    target_021e9280(self, 0);
    if (W(0x29ea0) != 0) {
        target_0200274c();
        W(0x29ea0) = 0;
    }
    target_0200136c(target_021ef320);
    W(0x29ea0) = target_02001304(target_021ef328, 0);
    target_02089fc4(P(0x29ea4), W(0x29ea0));
    target_02039bd8(P(0x1dbb4), P(0x29ea4), target_020315e4(target_021cb850), 0, 1, 1);
    target_021e9884(self);

    x = *(s32 *)(target_021ecd00 + 0x2c8);
    y = *(s32 *)(target_021ecd00 + 0x2cc) - 0x70;
    W(0xcd58) = x;
    W(0xcd5c) = y;
    x = *(s32 *)(target_021ecd00 + 0xc8);
    y = *(s32 *)(target_021ecd00 + 0xcc) - 0x70;
    W(0xd110) = x;
    W(0xd114) = y;

    target_0200ee2c(P(0xcca4), 0);
    target_0200ee2c(P(0xd05c), 0);
    target_0200ef44(P(0xd6f4), 0, 0);
    target_0200f388(P(0xd6f4), 0x48, 8, 0, target_020bfc00);
    target_0200ee2c(P(0xd6f4), 1);
    target_0200ea20(P(0x94ec), target_021a2b66 == 0 ? 1 : 0);
    target_0200ea20(P(0x937c), target_021a2b66 == 0 ? 1 : 0);
    target_02012198(P(0x1e414), 1, 0x10, 1, 1);
    target_02005ba4(P(0x285c), 0x23);
    {
        s32 r = target_0200c3cc(target_021a2760, target_021a2ca8 != 0 ? 0xa0004 : 0xa0003);
        target_020388fc(self, P(0x27e4), r, 0x260, 1, 0xb, 0xc, 0x14);
    }
    target_02038514(self, target_020bfc00, target_020bfc00);
    target_0200604c(target_020ca010, 0x16);
    if (target_02039dbc() != 0)
        target_02005f30(target_020ca010, 0x161);
}
}
