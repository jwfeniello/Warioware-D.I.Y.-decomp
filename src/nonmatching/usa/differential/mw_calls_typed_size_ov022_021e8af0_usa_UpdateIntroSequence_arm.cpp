/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateIntroSequence_021e8af0 ov022_021e8af0_usa_UpdateIntroSequence
#define CopyTilesWithDefault target_01ff87cc
#define SetControlVisibility target_0200ea20
#define SetAnimationIfChanged target_0200aa6c
#define CopyTilemapRectangle target_0200906c
#define LoadTileResourceAt target_02008fac
#define StartInterpolationReversed target_0200c558
#define SetSecondarySceneFrame target_021eb1f8
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define LinearInterpolate target_0200c4b8
#define _s32_div_f target_020b3f68
#define SetPrimarySceneFrame target_021eb180
#define FillTilemapRange target_02008e20
#define ApplySpriteIfEnabled target_02005b84
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

struct StepEntry { s32 limit; s32 a; s32 b; };

extern "C" {
extern s32 target_020c94f4[];
extern u8 target_021a0af8[];
extern u8 target_021a0ae4[];
extern u8 target_021a0b48[];
extern u8 target_021a0b34[];
extern u8 target_021a0a6c[];
extern u8 target_021ed7f0[];
extern StepEntry target_021eb6b8[];
void SetControlVisibility(void *, s32);
void SetAnimationIfChanged(void *, s32);
s32 StartInterpolationReversed(s32, s32, s32, s32, s32);
s32 LinearInterpolate(s32, s32, s32, s32, s32);
s32 _s32_div_f(s32, s32);
void CopyTilesWithDefault(void *, s32, s32);
void LoadTileResourceAt(void *, s32, void *);
void CopyTilemapRectangle(void *, s32, s32, s32, s32, void *, s32, s32);
void SetPrimarySceneFrame(u8 *, s32);
void SetSecondarySceneFrame(u8 *, s32, s32, s32);
void FillTilemapRange(void *, s32);
s32 GetSpriteShapeSizeIndex(s32);
void LoadPaletteFromBuffer(void *, void *, s32);
void ApplySpriteIfEnabled(void *, s32);
}

#define G(o) (target_020c94f4[(o) / 4])
#define W(o) (*(s32 *)(base + (o)))
#define H(o) (*(s16 *)(base + (o)))
#define P(o) ((void *)(base + (o)))

extern "C" s32 UpdateIntroSequence_021e8af0(u8 *base, s32 time)
{
    s32 t;
    s32 sel;
    s32 mode;
    s32 i;
    s32 d;
    s32 arg;
    s32 q;
    s32 v;
    s32 off;
    t = time >> 12;
    off = 0;
    mode = 0x16;

    switch (W(0x442d0)) {
    case 0:
        if (t > 0x3e) {
            off = -((t - 0x3e) * 2);
            SetControlVisibility(P(0x44160), 1);
        }
        if (t >= 0x51)
            SetAnimationIfChanged(P(0x44228), 7);
        mode = 6;
        break;
    case 1:
        if (t > 0xb6) {
            d = t - 0xb6;
            off = -(d * 2);
            if (d <= 8) {
                G(0xc8) = 8 - d;
                G(0x1f0) = 8 - d;
            }
        }
        if (t >= 0xc9) {
            SetAnimationIfChanged(P(0x44228), 9);
        } else if (t > 0xb6) {
            SetAnimationIfChanged(P(0x44228), 8);
            H(0x44174) = 0x80;
            H(0x44176) = 0x64;
            SetControlVisibility(P(0x44160), 1);
        }
        mode = 6;
        break;
    case 2:
        if (t > 0x12e) {
            d = t - 0x12e;
            off = -(d * 2);
            if (d <= 8)
                G(0x1f0) = d * 2;
        }
        if (t >= 0x141) {
            SetAnimationIfChanged(P(0x44228), 0xb);
        } else if (t > 0x12e) {
            SetAnimationIfChanged(P(0x44228), 0xa);
            H(0x44174) = 0x7c;
            H(0x44176) = 0x4b;
            SetControlVisibility(P(0x44160), 1);
        }
        mode = 6;
        break;
    case 3:
        G(0xc0) = StartInterpolationReversed(t, 0x169, 0x1a4, 0, 0x20);
        G(0x1e8) = StartInterpolationReversed(t, 0x169, 0x1a4, 0, 0x20);
        G(0xc8) = StartInterpolationReversed(t, 0x169, 0x1a4, 0x28, 0);
        G(0x1f0) = StartInterpolationReversed(t, 0x169, 0x1a4, 0x28, 0);
        break;
    case 4:
        if (_s32_div_f(t - 1, 10) % 2 != 0) {
            CopyTilesWithDefault(P(0x42384), 0x16, 0);
            LoadTileResourceAt(target_021a0af8, 0, P(0x42528));
        } else {
            CopyTilesWithDefault(P(0x4235c), 0x16, 0);
            LoadTileResourceAt(target_021a0af8, 0, P(0x42514));
        }
        if (t >= 0x1eb && t <= 0x21c) {
            W(0x442d4) = LinearInterpolate(t, 0x1eb, 0x21c, 0xc0000, 0);
            G(0x10) |= 2;
            v = W(0x442d4) >> 12;
            q = v / 8;
            CopyTilemapRectangle(target_021a0ae4, 0, (s16)q, 0x20, (s16)(0x19 - q), P(0x425b4), 0, 0);
            G(0xc0) = (-v) % 8;
        }
        break;
    case 5: {
        arg = 0;
        sel = 0;
        for (i = 0; i < 9; i++) {
            if (t - 0x294 <= target_021eb6b8[i].limit) {
                arg = target_021eb6b8[i].a;
                sel = target_021eb6b8[i].b;
                break;
            }
        }
        SetPrimarySceneFrame(base, arg);
        if (t <= 0x30c) {
            SetSecondarySceneFrame(base, sel, 0, 1);
            if (t > 0x294) {
                SetAnimationIfChanged(P(0x4369c), 0xe);
                SetControlVisibility(P(0x435d4), 1);
            }
            if (t > 0x2b2) {
                SetAnimationIfChanged(P(0x4352c), 0xe);
                SetControlVisibility(P(0x43464), 1);
            }
            if (t > 0x2d0) {
                SetAnimationIfChanged(P(0x433bc), 0xe);
                SetControlVisibility(P(0x432f4), 1);
            }
            if (t > 0x2ee) {
                SetAnimationIfChanged(P(0x4324c), 0xe);
                SetControlVisibility(P(0x43184), 1);
            }
        } else {
            SetSecondarySceneFrame(base, sel, 1, 1);
        }
        break;
    }
    }

    switch (W(0x442d0)) {
    case 0:
        if (t >= 0x78) {
            W(0x442d0) = 1;
            CopyTilesWithDefault(P(0x4244c), 0x16, 0);
            CopyTilemapRectangle(target_021a0af8, 0, 0, 0x20, 0x19, P(0x4258c), 0, 0x20);
            CopyTilesWithDefault(P(0x4244c), 0x26, 0);
            CopyTilemapRectangle(target_021a0b48, 0, 0, 0x20, 0x19, P(0x4258c), 0, 0);
            G(0xc8) = 8;
            G(0x1f0) = 8;
            SetControlVisibility(P(0x44160), 0);
        }
        break;
    case 1:
        if (t >= 0xf0) {
            W(0x442d0) = 2;
            CopyTilesWithDefault(P(0x42334), 0x16, 0);
            LoadTileResourceAt(target_021a0af8, 0, P(0x42500));
            CopyTilesWithDefault(P(0x42474), 0x26, 0);
            LoadTileResourceAt(target_021a0b48, 0, P(0x425a0));
            G(0xc8) = 0;
            G(0x1f0) = 0;
            SetControlVisibility(P(0x43ff0), 1);
            SetControlVisibility(P(0x44160), 0);
        }
        break;
    case 2:
        if (t >= 0x168) {
            W(0x442d0) = 3;
            CopyTilesWithDefault(P(0x423fc), 0x15, 0);
            CopyTilemapRectangle(target_021a0ae4, 0, 0, 0x20, 0x1c, P(0x42564), 0, 0x20);
            CopyTilesWithDefault(P(0x423fc), 0x25, 0);
            CopyTilemapRectangle(target_021a0b34, 0, 0, 0x20, 0x1c, P(0x42564), 0, 0);
            CopyTilesWithDefault(P(0x42424), 0x16, 0);
            CopyTilemapRectangle(target_021a0af8, 0, 0, 0x20, 0x1c, P(0x42578), 0, 0x20);
            CopyTilesWithDefault(P(0x42424), 0x26, 0);
            CopyTilemapRectangle(target_021a0b48, 0, 0, 0x20, 0x1c, P(0x42578), 0, 0);
            G(0x10) |= 2;
            G(0x138) |= 2;
            G(0xc0) = 0;
            G(0x1e8) = 0;
            G(0xc8) = 0x28;
            G(0x1f0) = 0x28;
            SetControlVisibility(P(0x43ff0), 0);
            SetControlVisibility(P(0x44160), 0);
        }
        break;
    case 3:
        if (t >= 0x1a4) {
            W(0x442d0) = 4;
            CopyTilesWithDefault(P(0x4235c), 0x16, 0);
            LoadTileResourceAt(target_021a0af8, 0, P(0x42514));
            CopyTilesWithDefault(P(0x423d4), 0x26, 0);
            LoadTileResourceAt(target_021a0b48, 0, P(0x42550));
            CopyTilesWithDefault(P(0x4249c), 0x15, 0);
            FillTilemapRange(target_021a0ae4, 0);
            W(0x442d4) = 0xc0000;
            G(0x10) &= ~2;
            G(0x138) &= ~2;
            G(0xc0) = 0;
            G(0x1e8) = 0;
            G(0xc8) = 0;
            G(0x1f0) = 0;
        }
        break;
    case 4:
        if (t >= 0x294) {
            W(0x442d0) = 5;
            LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(0x14), target_021ed7f0, 0);
            LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(0x24), target_021ed7f0, 0);
            G(0xc0) = 0;
            G(0x1e8) = 0;
            G(0xc8) = 0;
            G(0x1f0) = 0;
            G(0x10) &= ~2;
            G(0x138) &= ~2;
            ApplySpriteIfEnabled(P(0x411c8), 0x180);
        }
        break;
    case 5:
        break;
    }

    if (off > 0)
        off = 0;
    if (off < -16)
        off = -16;
    G(0x118) = 2;
    G(0x11c) = mode;
    G(0x12c) = off;
    G(0x240) = 2;
    G(0x244) = 0x16;
    G(0x254) = off;
    return t >= 0x384;
}
