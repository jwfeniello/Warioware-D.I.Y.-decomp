/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateOutroSequence ov022_021ea858_usa_UpdateOutroSequence
#define SaveFlagC9BAndShowTransferPrompt target_021eb640
#define SetControlVisibility target_0200ea20
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define StartWidgetMotionDefault target_0200d75c
#define ApplySpriteIfEnabled target_02005b84
#define _s32_div_f target_020b3f68
#define GetInputStateByte810 target_020059d8
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define UpdateAnimationTimer target_0200d814
#define SetPrimarySceneFrame target_021eb180
#define SetSecondarySceneFrame target_021eb1f8
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef long long s64;

struct StepEntry { s32 limit; s32 a; s32 b; };

extern "C" {
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_021a0a6c[];
extern u8 target_021ed7f0[];
extern u8 target_02227ed8[];
extern StepEntry SaveFlagC9BAndShowTransferPrompt[];
extern StepEntry target_021eb5f0[];
s64 _s32_div_f(s32, s32);
s32 GetInputStateByte810(void *);
void PlaySoundEffect(void *, s32);
void PlaySoundEffectAlt(void *, s32);
void ApplySpriteIfEnabled(void *, s32);
s32 GetSpriteShapeSizeIndex(s32);
void LoadPaletteFromBuffer(void *, void *, s32);
void SetControlVisibility(void *, s32);
void UpdateAnimationTimer(void *);
void StartWidgetMotionDefault(void *, s32, s32, s32, s32, s32);
void SetPrimarySceneFrame(u8 *, s32);
void SetSecondarySceneFrame(u8 *, s32, s32, s32);
}

#define G(o) (*(s32 *)(target_020c94f4 + (o)))
#define W(o) (*(s32 *)(base + (o)))
#define H(o) (*(s16 *)(base + (o)))
#define B(o) (*(u8 *)(base + (o)))
#define P(o) ((void *)(base + (o)))
#define REM(n, d) ((s32)(_s32_div_f((n), (d)) >> 32))

extern "C" void UpdateOutroSequence(u8 *base, s32 time)
{
    s32 t = time >> 12;
    s32 off = 0;
    s32 a;
    s32 b;
    s32 i;
    s32 r;

    switch (W(0x44448)) {
    case 0:
        i = 0;
        r = REM(t, 0x1e);
        for (; i < 4; i++) {
            if (r <= SaveFlagC9BAndShowTransferPrompt[i].limit) {
                a = SaveFlagC9BAndShowTransferPrompt[i].a;
                b = SaveFlagC9BAndShowTransferPrompt[i].b;
                break;
            }
        }
        if (t >= 0x6e)
            off = -((t - 0x6e) * 8);
        break;
    case 1: {
        s32 u = t - 0x76;
        if (GetInputStateByte810(target_020c97d8) != 0) {
            PlaySoundEffect(P(0x43fe8), 0x130);
            switch (W(0x4444c)) {
            case 0:
            case 1:
                W(0x4444c) = W(0x4444c) + 1;
                break;
            default:
                W(0x4444c) = 1;
                break;
            }
        }
        a = target_021eb5f0[W(0x4444c)].limit;
        b = target_021eb5f0[W(0x4444c)].a;
        if (u >= 0xe6)
            off = -((u - 0xe6) * 8);
        break;
    }
    case 2:
        i = 0;
        r = REM(t - 0x166, 0x1e);
        for (; i < 4; i++) {
            if (r <= SaveFlagC9BAndShowTransferPrompt[i].limit) {
                a = SaveFlagC9BAndShowTransferPrompt[i].a;
                b = SaveFlagC9BAndShowTransferPrompt[i].b;
                break;
            }
        }
        break;
    }

    switch (W(0x44448)) {
    case 0:
        if (t >= 0x76) {
            W(0x44448) = 1;
            ApplySpriteIfEnabled(P(0x411c8), 0x1b7);
            LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(0x14), target_02227ed8, 0);
            LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(0x24), target_02227ed8, 0);
            for (i = 0; i < 4; i++)
                SetControlVisibility(base + 0x43184 + i * 0x170, 0);
            for (i = 0; i < 3; i++)
                SetControlVisibility(base + 0x42d34 + i * 0x170, 0);
            SetControlVisibility(P(0x442d8), 0);
            a = target_021eb5f0[W(0x4444c)].limit;
            b = target_021eb5f0[W(0x4444c)].a;
        }
        break;
    case 1:
        if (t >= 0x166) {
            W(0x44448) = 2;
            LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(0x14), target_021ed7f0, 0);
            LoadPaletteFromBuffer(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(0x24), target_021ed7f0, 0);
            for (i = 0; i < 4; i++)
                SetControlVisibility(base + 0x43184 + i * 0x170, i < W(0x411f4));
            for (i = 0; i < 3; i++)
                SetControlVisibility(base + 0x42d34 + i * 0x170, 1);
            H(0x442ec) = 0;
            H(0x442ee) = 0;
            UpdateAnimationTimer(P(0x442fc));
            StartWidgetMotionDefault(P(0x442fc), 0, 0xc, 0xb4, 0x7f, 0);
            StartWidgetMotionDefault(P(0x442fc), 0x5b, 0xc, 0xb4, 0x7f, 1);
            StartWidgetMotionDefault(P(0x442fc), 0x69, 0xc, 0x140, 0x7f, 1);
            B(0x44304) &= ~2;
            SetControlVisibility(P(0x442d8), 1);
            PlaySoundEffectAlt(P(0x43fe8), 0);
            ApplySpriteIfEnabled(P(0x411c8), 0x1b8);
        }
        break;
    case 2:
        break;
    }

    SetPrimarySceneFrame(base, a);
    SetSecondarySceneFrame(base, b, 1, 0);

    if (off > 0)
        off = 0;
    if (off < -16)
        off = -16;
    G(0x118) = 2;
    G(0x11c) = 0x16;
    G(0x12c) = off;
    G(0x240) = 2;
    G(0x244) = 0x16;
    G(0x254) = off;
}
