/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCanvasZoom ov017_021f15a0_usa_Function
#define MathOp208f764ThenConvert target_0208f6e8
#define ClampInt_021f17f0 target_021f17f0
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define DrawSelectionFrame target_021f2d0c
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef long long s64;

extern "C" {
void ClampCanvasScrollAndUpdateArrows(u8 *self);
s32 MathOp208f764ThenConvert(s32 v);
void ClampInt_021f17f0(s32 *p, s32 lo, s32 hi);
void DrawSelectionFrame(u8 *self);
void DrawGraphicsEditorBrushPanel_021f33b0(u8 *self);

extern u8 target_020c94f4[];
}

#define E32(off) (*(s32 *)(self + 0x1d000 + (off)))
#define G32(off) (*(s32 *)(target_020c94f4 + (off)))
#pragma always_inline on
static inline s32 FX_Mul(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
#define FX_MUL(a, b) FX_Mul(a, b)

extern "C" void UpdateCanvasZoom(u8 *self)
{
    s32 l[2];
    int changed;
    s32 z, s, m;

    ClampCanvasScrollAndUpdateArrows(self);
    changed = 0;
    l[1] = E32(0xd64) << 12;
    l[0] = E32(0xd68) << 12;
    if (E32(0xd98) != (E32(0xd84) << 12)) {
        changed = 1;
        E32(0xd98) = E32(0xd98) + E32(0xd9c);
    }
    s = MathOp208f764ThenConvert(E32(0xd98)) & ~0xf;
    G32(0x94) = s;
    G32(0x98) = 0;
    G32(0x9c) = 0;
    G32(0xa0) = s;
    z = MathOp208f764ThenConvert(s);
    if (E32(0xd98) < (E32(0xd8c) << 12))
        s = MathOp208f764ThenConvert(E32(0xd8c) << 12) & ~0xf;

    m = FX_MUL(((E32(0xd8c) * E32(0xd54)) / 2) << 12, s);
    ClampInt_021f17f0(&l[1], m, (E32(0xd54) << 12) - m);
    m = FX_MUL(((E32(0xd8c) * E32(0xd58)) / 2) << 12, s);
    ClampInt_021f17f0(&l[0], m, (E32(0xd58) << 12) - m);

    G32(0xac) = (FX_MUL(l[1] - ((E32(0xd54) / 2) << 12), z) - (0x80 - E32(0xd44)) * (z - 0x1000)) / 4096;
    G32(0xb0) = (FX_MUL(l[0] - ((E32(0xd58) / 2) << 12), z) - (0x60 - E32(0xd48)) * (z - 0x1000)) / 4096;

    if (changed) {
        DrawSelectionFrame(self);
        if (E32(0xd98) == (E32(0xd84) << 12)) {
            s32 a, b;
            self[0x1cda5] = self[0x1cda6];
            DrawGraphicsEditorBrushPanel_021f33b0(self);
            a = E32(0xd84) * E32(0xd5c);
            b = E32(0xd84) * E32(0xd60);
            if (a > E32(0xddc))
                a = E32(0xddc);
            if (b > E32(0xde0))
                b = E32(0xde0);
            *(s16 *)(self + 0x1b98a) = a / 2;
            *(s16 *)(self + 0x1b98c) = b / 2;
        }
    }
}
