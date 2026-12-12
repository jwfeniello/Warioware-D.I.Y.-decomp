/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitGraphicsZoomedEditMode ov017_021e80e4_usa_Function
#define SelectNodeEntry target_02011cc8
#define _s32_div_f target_020b3f68
#define ResetMenuSoundState target_02005f8c
#define StartScreenFadeOnce target_02005f30
#define ActivateButtonAndPlaySound target_02037bd4
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define GetFrameTileDataPtr target_021f5f54
#define ReadPackedTileRegion target_01ff8ab0
#define RenderStampListIcons target_021f20c4
#define LoadStampSheetAndRenderIcons target_021f2358
#define GetGraphicsEditTargetData target_021f5ec8
#define ResetGraphicsCanvasForAssetType target_021e4ff0
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
#define ApplyGraphicsEditorToolMode target_021e6d18
#define SetWidgetValueAndAnimate target_02039324
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define SaveWidgetPositionAndReset target_0200ee98
#define StartSlideInFromLeft target_0200f3b4
#define InitFirstFramePreview target_021f2a18
#define ResetGraphicsFrameAnim target_021f34a4
#define SetCanvasFrameSprites target_021f43ec
#define IsSceneModeInRange3To5 target_021e3080
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define FillTilemapRange target_02008e20
#define IsSceneEnabled target_02039dbc
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long long u64;

extern "C" {
void ActivateButtonAndPlaySound(u8 *o, int a, int b, int c, int d);
void ApplyGraphicsSelection(u8 *o);
void FinishGraphicsToolStep_021f4ea4(u8 *o);
int GetFrameTileDataPtr(u8 *o, s32 v);
void ReadPackedTileRegion(u8 *c, int v);
int _s32_div_f(int num, int den);
void SelectNodeEntry(u8 *a, s16 b);
void RenderStampListIcons(u8 *o);
void LoadStampSheetAndRenderIcons(u8 *o);
int GetGraphicsEditTargetData(u8 *o, s32 a, s32 b);
void ResetGraphicsCanvasForAssetType(u8 *o, s32 a, int b);
void PositionGraphicsToolCursor_021f35e0(u8 *o);
void ApplyGraphicsEditorToolMode(u8 *o);
void SetWidgetValueAndAnimate(u8 *o, int b);
int GetMessageString(u8 *a, int b);
void SetPromptTextImmediate(u8 *o, int v);
void SaveWidgetPositionAndReset(u8 *a);
struct Pad38 { u8 pad[0x38]; };
struct Base38 { u8 x; };
struct Obj38 : Pad38, Base38 {};
void StartSlideInFromLeft(u8 *a, int b, int c, Base38 *d, u64 e);
void InitFirstFramePreview(u8 *o);
void ResetGraphicsFrameAnim(u8 *o);
void SetCanvasFrameSprites(u8 *o);
int IsSceneModeInRange3To5(u8 *o);
void DrawGraphicsEditorBrushPanel_021f33b0(u8 *o);
void FillTilemapRange(u8 *a, int b);
int IsSceneEnabled(void);
void ResetMenuSoundState(u8 *a, int b);
void StartScreenFadeOnce(u8 *a, int b);
void SetControlVisibility(u8 *a, int b);

extern s32 target_021a2c88;
extern s32 target_021a2c94;
extern s32 target_021a2bb4;
extern s16 target_021a2b78;
extern s16 target_020c0b5c;
extern u8 gMessageBank[];
extern u32 target_020bfc00[];
extern u8 target_021a0ae4[];
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 *target_021a0a6c[];
}

#define O8(off) (*(u8 *)(o + (off)))
#define S16(off) (*(s16 *)(o + (off)))
#define O32(off) (*(s32 *)(o + (off)))
#define IS_G (target_021a2c94 == 2 || target_021a2c94 == 5)
#define CUR (o + 0x1ce40 + (target_021a2c88 << 8) + (O32(0x1dd40) << 7))
/* Division helper: quotient in r0, remainder in r1. */
#define DIVMOD(n, d) (((u64(*)(int, int))_s32_div_f)((n), (d)))
#define REM(n, d) ((s32)(DIVMOD(n, d) >> 32))

extern "C" void ExitGraphicsZoomedEditMode(u8 *o, int a)
{
    int i;

    ActivateButtonAndPlaySound(o, a, 0, 1, 0);
    ApplyGraphicsSelection(o);
    FinishGraphicsToolStep_021f4ea4(o);
    O32(0x1cd94) = 0;
    {
        int v = GetFrameTileDataPtr(o, O32(0x1de04));
        ReadPackedTileRegion(CUR, v);
    }

    if (O8(0x1cd9d) == 0) {
        int r5 = IS_G ? 1 : 2;
        { int q = _s32_div_f(O32(0x1de04), 0xe); target_021a2bb4 = q + ((s32)((u32)O32(0x2534) >> 1) - r5); }
        target_021a2b78 = (s16)REM(O32(0x1de04), 0xe);
        O32(0x1ddf4) = O32(0x1ddf8);
        SelectNodeEntry(o + 0x654c, O32(0x1ddf4) == target_021a2bb4 ? target_021a2b78 : -1);
        RenderStampListIcons(o);
    } else {
        O32(0x1de0c) = _s32_div_f(O32(0x1de04), 0xb);
        S16(0x1de08) = (s16)REM(O32(0x1de04), 0xb);
        O32(0x1de10) = O32(0x1de14);
        SelectNodeEntry(o + 0x48f8, IS_G ? 4 : 3);
        SelectNodeEntry(o + 0x7bfc, O32(0x1de10) == O32(0x1de0c) ? S16(0x1de08) : -1);
        LoadStampSheetAndRenderIcons(o);
    }

    O8(0x1cd9c) = 0;
    O32(0x1dd94) = 1;
    O32(0x1dd84) = O32(0x1dd88);
    O32(0x1dd4c) = O32(0x1dd6c);
    O32(0x1dd50) = O32(0x1dd70);
    ResetGraphicsCanvasForAssetType(o, target_021a2c88, GetGraphicsEditTargetData(o, target_021a2c94, target_021a2c88));
    PositionGraphicsToolCursor_021f35e0(o);
    S16(0x1cd98) = S16(0x1cd9a);
    if (O8(0x1cd9d) == 0)
        SelectNodeEntry(o + 0x2b8c, target_020c0b5c);
    else
        SelectNodeEntry(o + 0x2b8c, 6);
    ApplyGraphicsEditorToolMode(o);
    SetWidgetValueAndAnimate(o, 0);
    SetPromptTextImmediate(o, GetMessageString(gMessageBank, O8(0x1cd9d) + 0xf006b));
    SaveWidgetPositionAndReset(o + 0x1c940);
    StartSlideInFromLeft(o + 0x1c940, 0x20, 8, static_cast<Base38 *>((Obj38 *)o), *(u64 *)target_020bfc00);
    O8(0x1c96c) &= ~1;
    InitFirstFramePreview(o);
    ResetGraphicsFrameAnim(o);
    O8(0xb344) = (O8(0xb344) & ~1) | 1;
    O8(0xda54) &= ~1;
    SetCanvasFrameSprites(o);
    if (IsSceneModeInRange3To5(o) == 0)
        DrawGraphicsEditorBrushPanel_021f33b0(o);
    else
        FillTilemapRange(target_021a0ae4, 0);
    *(s32 *)(target_020c94f4 + 0x198) = target_021a2c94 == 1 ? 3 : 1;

    if (O8(0x1cd9d) == 0 && IsSceneEnabled()) {
        if (S16(0x2c62) == 5) {
            ResetMenuSoundState(target_020ca010, 0x10);
            StartScreenFadeOnce(target_020ca010, O8(0x1cdc4) ? 0x14b : 0x165);
        } else {
            ResetMenuSoundState(target_020ca010, 0x10);
            StartScreenFadeOnce(target_020ca010, O8(0x1cdc4) ? 0x10f : 0x164);
        }
    }

    {
    int g = IS_G ? 1 : 0;
    if (g) {
        for (i = 2; i < 14; i++)
            SetControlVisibility(o + 0x6634 + i * 0x174, 1);
    }
    }

    O8(0x1cd9d) = 0;
    *(u16 *)(target_021a0a6c[1] + 0x22) = 0x6b2e;
    *(u16 *)(target_021a0a6c[7] + 0x22) = 0x6b2e;
}
