/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordListScene ov011_021deca4_usa_Function
#define SetControlVisibility target_0200ea20
#define SetAnimationIfChanged target_0200aa6c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSceneControlsVisibility_ov011 target_021e26e8
#define DisplayTwoLineSceneMessage target_021e14fc
#define GetTouchPosition target_020059b4
#define UpdateSlidingPanelControls target_021e2aa8
#define gTouchInput target_020c97d8
#define SpawnSceneMotionSprite target_021e19d8
#define LoadScreenTilemap target_02009380
#define gMainBg1 target_021a0ae4
#define AdvanceSequenceCounter target_02001c50
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define UpdateFallingSceneParticles target_021e24f4
#define UpdateSlidingScenePanels target_021e2804
#define UpdateScrollingBackground target_021e2b54
#define ResetSceneMotionSlots target_021e14b8
#define HandleRecordListTouchMotion target_021e0b74
#define StartInterpolationReversed target_0200c558
#define LinearInterpolate target_0200c4b8
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFile_02007a6c target_02007a6c
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define UpdateSceneParticles target_021e22f8
#define UpdateSceneMotionEvents target_021e18fc
#define gPalettes target_021a0a6c
#define gSaveManagerHigh target_021cad24
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
void AdvanceSequenceCounter(u8 *, s32);
u8 *GetTouchPosition(u8 *);
void SpawnSceneMotionSprite(u8 *, s32, s32);
void PlaySoundEffect(u8 *, s32);
void PlaySoundEffectAlt(u8 *, s32);
void SndPlayerSetTrackPan(u8 *, s32, s32);
void NNS_SndPlayerSetTrackPitch(u8 *, s32, s32);
void UpdateFallingSceneParticles(u8 *);
void UpdateSlidingScenePanels(u8 *);
void UpdateScrollingBackground(u8 *);
void SetSceneControlsVisibility_ov011(u8 *);
void SetControlVisibility(u8 *, s32);
void SetAnimationIfChanged(u8 *, s32);
void SetSpriteAnimationIndex(u8 *, s32);
void DisplayTwoLineSceneMessage(u8 *, s32);
void UpdateSlidingPanelControls(u8 *);
void target_021e06b8(u8 *, s32);
void ResetSceneMotionSlots(u8 *);
void HandleRecordListTouchMotion(u8 *, s32);
void LoadScreenTilemap(u8 *, u8 *, s32, s32);
s32 StartInterpolationReversed(s32, s32, s32, s32, s32);
s32 LinearInterpolate(s32, s32, s32, s32, s32);
s32 GetSpriteShapeSizeIndex(s32);
void LoadPaletteFile_02007a6c(u8 *, u8 *, s32, s32, s32);
void ResetMenuSoundState(u8 *, s32);
void ShowControlWithParams(u8 *, s32, s32, s32, s32);
void UpdateSceneParticles(u8 *);
void UpdateSceneMotionEvents(u8 *);

extern u8 gTouchInput[];
extern u8 target_021e47a0[];
extern u8 gMainBg1[];
extern u8 target_021e6344[];
extern u8 target_021e635c[];
extern u8 target_021e637c[];
extern u8 gPalettes[];
extern u8 target_021a4d24[];
extern u8 gSaveManagerHigh[];
extern u8 gScreens[];
extern u8 target_020ca010[];
extern u8 target_021e5b20[];
}

#define W(o) (*(s32 *)(t + (o)))
#define H(o) (*(u16 *)(t + (o)))
#define VB (*(s32 *)(t + (*(s32 **)t)[-3] + 0x1c))

struct Pos2 { s32 v[2]; };
struct VObj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
#define VCALL(o) ((VObj *)(t + (o)))->v3(VB)
#define COMMIT() AdvanceSequenceCounter(t + 0x1494c, VB)
#define TIME W(0x14958)
#define SPEED W(0x150a8)
#define TABLE(i) (*(s32 *)(target_021e47a0 + (i) * 0x4c))

#define Decay(t, step, min) do { s32 s_ = SPEED - (step); SPEED = s_; if (s_ < (min)) SPEED = (min); } while (0)

extern "C" void UpdateRecordListScene(u8 *t)
{
    if (t[0x14948] != 0) {
        VCALL(0x1418c);
        VCALL(0x255c);
        VCALL(0x146b4);
    } else {

    COMMIT();
    W(0x14968) = 0;
    s32 down = *(u16 *)(GetTouchPosition(gTouchInput) + 4) != 0;
    if (down) {
        u16 x = *(u16 *)(GetTouchPosition(gTouchInput) + 0);
        u16 y = *(u16 *)(GetTouchPosition(gTouchInput) + 2);
        SpawnSceneMotionSprite(t, (s16)x, (s16)y);
        if (W(0x14bf8) != -1) {
            s32 sx = (s32)(x + W(0x14bf8)) / 2;
            s32 sy = (s32)(y + W(0x14bfc)) / 2;
            SpawnSceneMotionSprite(t, (s16)sx, (s16)sy);
        } else {
            PlaySoundEffect(t + 0x150c8, 0x13d);
        }
        s32 px = (s32)x - 0x80;
        if (px < -0x80)
            px = -0x80;
        if (px > 0x7f)
            px = 0x7f;
        SndPlayerSetTrackPan(t + 0x150c8, 0xffff, px);
        s32 py = -(s32)(y - 0x60) * 8;
        if (py < -0x8000)
            py = -0x8000;
        if (py > 0x7fff)
            py = 0x7fff;
        NNS_SndPlayerSetTrackPitch(t + 0x150c8, 0xffff, py);
        W(0x14bf8) = x;
        W(0x14bfc) = y;
    } else {
        if (W(0x14bf8) != -1)
            PlaySoundEffectAlt(t + 0x150c8, 0x10);
        W(0x14bf8) = -1;
        W(0x14bfc) = -1;
    }

    UpdateFallingSceneParticles(t);
    UpdateSlidingScenePanels(t);
    UpdateScrollingBackground(t);

    switch (W(0x1494c)) {
    case 0:
        if (TIME >= 0x1e0000) {
            SetSceneControlsVisibility_ov011(t);
            W(0x14950) = 1;
            COMMIT();
        }
        break;
    case 1:
        Decay(t, 0x200, 0x1000);
        if (TIME >= 0x14000) {
            SetControlVisibility(t + 0x12564, 1);
            SetAnimationIfChanged(t + 0x1262c, 0x12);
            SetControlVisibility(t + 0x126d4, 1);
            SetSpriteAnimationIndex(t + 0x1279c, 0x14);
            SetControlVisibility(t + 0x12844, 1);
            SetSpriteAnimationIndex(t + 0x1290c, 0x14);
            W(0x14950) = 2;
            COMMIT();
        }
        break;
    case 2:
        Decay(t, 0x200, 0x1000);
        if (TIME >= 0x46000) {
            DisplayTwoLineSceneMessage(t, TABLE(W(0x14964)) + 0x3a0003);
            SetSpriteAnimationIndex(t + 0x1262c, 0x13);
            SetControlVisibility(t + 0x126d4, 0);
            SetControlVisibility(t + 0x12844, 0);
            W(0x14950) = 3;
            COMMIT();
        }
        break;
    case 3:
        Decay(t, 0x200, 0x1000);
        if (TIME >= 0x1e000) {
            UpdateSlidingPanelControls(t);
            target_021e06b8(t, W(0x14964));
            W(0x14950) = 4;
            COMMIT();
        }
        break;
    case 4: {
        if (TIME > 0xd2000)
            ResetSceneMotionSlots(t);
        s32 all = 1;
        s32 i;
        if (W(0x14b64) == 0)
            all = 0;
        for (i = 0; i < W(0x14b64); i++) {
            HandleRecordListTouchMotion(t, i);
            if (*(s32 *)(t + i * 0x54 + 0x149bc) != 0)
                all = 0;
        }
        if (all) {
            s32 s = SPEED + 0x100;
            SPEED = s;
            if (s > 0x6000)
                SPEED = 0x6000;
        } else {
            Decay(t, 0x200, 0x1000);
        }
        if (TIME < 0xf0000)
            break;
        for (i = 0; i < W(0x14b64); i++) {
            if (*(s32 *)(t + i * 0x54 + 0x149bc) != 0) {
                W(0x14b88) = 0;
                t[0x14b8c] = 0;
            }
        }
        W(0x14964) = W(0x14964) + 1;
        for (i = 0; i < 6; i++) {
            SetControlVisibility(t + 0x287c + i * 0x170, 0);
            SetControlVisibility(t + 0x287c + (i + 6) * 0x170, 0);
            SetControlVisibility(t + 0x287c + (i + 12) * 0x170, 0);
        }
        s32 n = W(0x14964);
        if (n >= 0x3f) {
            H(0x130d8) = (H(0x130d8) & ~0xc00) | 0x400;
            H(0x133b8) = (H(0x133b8) & ~0xc00) | 0x400;
            LoadScreenTilemap(gMainBg1, target_021e6344, 0, 0);
            SetSceneControlsVisibility_ov011(t);
            W(0x14960) = 0;
            W(0x14950) = 5;
            COMMIT();
        } else if (TABLE(n) == -1) {
            target_021e06b8(t, n);
            W(0x14950) = 4;
            COMMIT();
        } else {
            SetSceneControlsVisibility_ov011(t);
            W(0x14950) = 1;
            COMMIT();
        }
        break;
    }
    case 5:
        Decay(t, 0x40, 0x100);
        if (W(0x14960) == 0 && TIME > 0x14000) {
            SetControlVisibility(t + 0x12564, 1);
            SetAnimationIfChanged(t + 0x1262c, 0x12);
            SetControlVisibility(t + 0x126d4, 1);
            SetAnimationIfChanged(t + 0x1279c, 0x14);
            SetControlVisibility(t + 0x12844, 1);
            SetAnimationIfChanged(t + 0x1290c, 0x14);
            W(0x14960) = 1;
        }
        if (W(0x14960) == 1 && TIME > 0x5a000) {
            if (t[0x14b8c] != 0) {
                DisplayTwoLineSceneMessage(t, 0x3a0001);
                if (target_021a4d24[0xca8] == 0) {
                    target_021a4d24[0xca8] = 1;
                    gSaveManagerHigh[0xb08] = 1;
                }
            } else {
                DisplayTwoLineSceneMessage(t, 0x3a0000);
            }
            SetSpriteAnimationIndex(t + 0x1262c, 0x13);
            SetControlVisibility(t + 0x126d4, 0);
            SetControlVisibility(t + 0x12844, 0);
            W(0x14960) = 2;
        }
        if (W(0x14960) == 2 && TIME > 0x78000) {
            UpdateSlidingPanelControls(t);
            W(0x14960) = 3;
        }
        if (TIME > 0xf0000) {
            W(0x14950) = 6;
            COMMIT();
        }
        break;
    case 6: {
        Decay(t, 0x40, 0x100);
        s32 r = StartInterpolationReversed(TIME >> 12, 1, 0xf0, 0x30000, 0);
        W(0x15084) = r;
        *(s32 *)(gScreens + 0x1f8) = r >> 12;
        if (TIME > 0xf0000) {
            SetSceneControlsVisibility_ov011(t);
            W(0x14960) = 0;
            LoadScreenTilemap(gMainBg1, target_021e635c, 0, 0);
            W(0x14950) = 7;
            COMMIT();
        }
        break;
    }
    case 7: {
        Decay(t, 0x40, 0x100);
        s32 r = LinearInterpolate(TIME >> 12, 1, 0xf0, 0x1f000, 0x23000);
        H(0x133da) = r >> 12;
        s32 idx = 0xd;
        if (r >= 0x22000)
            idx = 0xb;
        else if (r >= 0x20000)
            idx = 0xc;
        s32 q = GetSpriteShapeSizeIndex(0x24);
        LoadPaletteFile_02007a6c(gPalettes + q * 0xc, target_021e637c, 0x1a0, idx << 5, 0x20);
        if (W(0x14960) == 0 && TIME > 0x14000) {
            SetControlVisibility(t + 0x12564, 1);
            SetAnimationIfChanged(t + 0x1262c, 0x12);
            SetControlVisibility(t + 0x126d4, 1);
            SetAnimationIfChanged(t + 0x1279c, 0x14);
            SetControlVisibility(t + 0x12844, 1);
            SetAnimationIfChanged(t + 0x1290c, 0x14);
            W(0x14960) = 1;
        }
        if (W(0x14960) == 1 && TIME > 0x5a000) {
            DisplayTwoLineSceneMessage(t, 0x3a0002);
            SetSpriteAnimationIndex(t + 0x1262c, 0x13);
            SetControlVisibility(t + 0x126d4, 0);
            SetControlVisibility(t + 0x12844, 0);
            W(0x14960) = 2;
        }
        if (W(0x14960) == 2 && TIME > 0x78000) {
            UpdateSlidingPanelControls(t);
            W(0x14960) = 3;
        }
        if (TIME > 0xf0000) {
            W(0x14950) = 8;
            COMMIT();
        }
        break;
    }
    case 9:
        break;
    case 8:
        if (TIME > 0x1e0000) {
            ResetMenuSoundState(target_020ca010, 0x10);
            ShowControlWithParams(t + 0x146b4, 2, 0x10, 1, 1);
            Pos2 p;
            p.v[0] = *(s32 *)(target_021e5b20 + 0x38);
            p.v[1] = *(s32 *)(target_021e5b20 + 0x3c) - 0x70;
            *(Pos2 *)(t + 0x14768) = p;
            W(0x14950) = 9;
            COMMIT();
        }
        break;
    }

    UpdateSceneParticles(t);
    UpdateSceneMotionEvents(t);
    VCALL(0x38);
    }
}
