/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSaveRestorePrompt ov013_021e13d8_usa_point_update
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define Thunk_InitScene_021e3460 target_021e3460
#define StartTransferTransitionPrompt target_021e4224
#define AreTrackEntriesEmpty target_0202e728_a3
#define AreAllSoundPatternsActive target_021e2044_a1
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CheckFileExistsWhenIdle target_0200604c
#define GetSpriteShapeSizeIndex target_02007eb0
#define DrawGlyphToImageBuffer target_02039a64
#define IsSceneEnabled target_02039dbc
#define CheckScriptSceneReady target_02046d6c
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
#define IsSoundPatternInactive_021dff98 target_021dff98
#define PickRandomSceneVariant_021e20ac target_021e20ac
#define GetMessageString target_0200c3cc
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadTwoResources target_0200136c_a2
#define ApplyDisplaySettings target_02003e9c_a3
#define FillTilemapRange target_02008e20_a4
#define SetSpriteAnimationIndex target_0200aa2c_a3
#define SetControlVisibility target_0200ea20_a3
#define SetAnimationActive target_0200ee2c_a6
#define StartSlideInFromLeft target_0200f3b4_a6
#define InitTempoTiming target_020346e8_a3
#define ConfigurePromptWindow_020386ec target_020386ec_a2
#define WriteEditedText_0203b55c target_0203b55c_a4
#define NNS_SndPlayerSetVolume target_0208c368_a3
#define ShowPreviewEntryAnimations target_021e1684_a3
#define HideBgLayers_021e1984 target_021e1984_a3
#define ReleaseImageBuffer target_01ff8364
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define LoadSceneResourceDefault target_02007a58
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define SetSceneLayerParams target_02008ddc
#define ReleaseTileBuffer target_02008dec
#define LoadTileResourceAt target_02008fac
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define UpdateAnimationTimer target_0200d814
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define SelectNodeEntry target_02011cc8
#define SetWidgetHandler target_02011dbc
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define ResetScrollState target_02017330
#define InitTrackEntries target_0202e688
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define InitSceneMessageWindow target_02038de4
#define InitSceneScriptControls target_02039d9c
#define GetScenePromptConfig target_0203a2dc
#define ReleaseWidgetBuffers target_0203b2e8
#define HideControlAndRefresh target_02045e50
#define InitSceneScriptSpriteControl target_02046ca8
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define ReleaseSceneResources_021dffd4 target_021dffd4
#define PositionArrangementTimelineMarkers target_021e1d4c
#define DrawSceneEditTextLabels_021e1df0 target_021e1df0
#define SetPreviewPlaybackTimedAnimation target_021e1e60
#define UpdatePreviewTempoAnimation target_021e1f64
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e215c;
extern M2C_UNK target_021e2164;
extern M2C_UNK target_021e216c;
extern M2C_UNK SceneThunk_CallMember38Virtual08_021e3440;
extern M2C_UNK Thunk_InitScene_021e3460;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c24;
extern s32 target_021e21ac;
extern s32 target_021e222c;
extern s32 target_021e23ac;
extern s32 target_021e25ac;
extern s32 target_021e35e4;
extern s32 target_021e3624;
extern s32 target_021e3664;
extern s32 target_021e36e4;
extern s32 target_021e3a64;
extern s32 target_021e3b64;
extern s32 StartTransferTransitionPrompt;
extern s32 target_021e4230;
extern s32 target_021e423c;
extern s32 target_021e4248;
extern s32 target_021e4254;
extern s32 target_021e4260;
extern s32 target_021e426c;
extern s32 target_021e4278;
extern s32 target_021e4284;
extern s32 target_021e4290;
extern s32 target_021e429c;
extern s32 target_021e42b0;
extern s32 target_021e42c4;
extern u8 target_021a2b5e;
extern void *target_021cb850;
s32  AreTrackEntriesEmpty(s32, s32, s32);
s32  AreAllSoundPatternsActive(s32);
s32 LoadCanvasCharFileWithFormat(void *, M2C_UNK *, s32, s32);
s32 CheckFileExistsWhenIdle(void *, s32);
s32 GetSpriteShapeSizeIndex(s32);
s32 DrawGlyphToImageBuffer(void *, void *, s32, s32);
s32 IsSceneEnabled(void);
s32 CheckScriptSceneReady(void *);
s32 NNS_SndArcPlayerStartSeqArcEx(s32, s32, s32, s32, s32, s32);
s32 _s32_div_f(s32, s32);
s32 IsSoundPatternInactive_021dff98(void *, s32);
s32 PickRandomSceneVariant_021e20ac(void);
s8 * GetMessageString(M2C_UNK *, s32);
u32 * LoadAndRegisterPaletteFile(void *, M2C_UNK *, s32);
u32 * LoadAndRegisterTextureFile(void *, M2C_UNK *, s32);
void  LoadTwoResources(M2C_UNK *, s32);
void  ApplyDisplaySettings(s32, s32, s32);
void  FillTilemapRange(void *, u16, s32, s32);
void  SetSpriteAnimationIndex(void *, s16, s32);
void  SetControlVisibility(void *, s32, s32);
void  target_0200ea20_a4(void *, s32, s32, s32);
void  SetAnimationActive(void *, s32, s32, s32, s32, s32);
void  StartSlideInFromLeft(void *, s32, u16, void *, s32, s32);
void  InitTempoTiming(void *, s32, s32);
void  ConfigurePromptWindow_020386ec(void *, void *);
void  WriteEditedText_0203b55c(void *, u8 *, s32, s32);
void  NNS_SndPlayerSetVolume(void **, s8, s32);
void  ShowPreviewEntryAnimations(void *, s32, s32);
void  HideBgLayers_021e1984(s32, s32, s32);
void ReleaseImageBuffer(void *);
void target_0200136c(M2C_UNK *);
void FreeHeapLocked(void);
void DestructSceneBase(void *);
void PlaySoundEffect(void *, s32);
void StartScreenFadeOnce(void *, s32);
void ResetMenuSoundState(void *, s32);
void LoadSceneResourceDefault(s32, M2C_UNK *, s32);
void LoadBgPaletteSlot(s32, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void SetSceneLayerParams(void *, s16, s32);
void ReleaseTileBuffer(void *);
void target_02008e20(void *, u16);
void LoadTileResourceAt(void *, s32, void *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void ResetBackgroundLayers(M2C_UNK *);
void target_0200aa2c(void *, s16);
void LoadSceneCharResource(s32, M2C_UNK *, s32, s32);
void LoadMessageBank(M2C_UNK *, s32);
void FreeResourceSlot(M2C_UNK *, s32);
void UpdateAnimationTimer(void *);
void target_0200ea20(void *, s32);
void target_0200ee2c(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void RestartControlAnimation(void *, u16);
void AttachChildToVector_02010eb0(void *, void *);
void AttachSpriteWidgetToVector(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
void SetSpriteAnimParams(void *, s32, s32, s32);
void SetEntryAnimation(void *, s32, s32);
void SelectNodeEntry(void *, s16);
void SetWidgetHandler(void *, void *, s32, s32);
void AttachSpriteWidgetWithCallbacks(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ResetScrollState(void *);
void InitTrackEntries(void *);
void target_020346e8(void *, s32);
void InitializeScenePromptControls(void *);
void DestroySceneWidgetResources(void);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SizePromptToText(void *, void *, s32, s32, u8, s16, s16, s32);
void InitSceneMessageWindow(void *, s32);
void InitSceneScriptControls(void *);
void GetScenePromptConfig(void *, u32);
void ReleaseWidgetBuffers(void *);
void target_0203b55c(void *, u8 *, s32);
void HideControlAndRefresh(void *);
void InitSceneScriptSpriteControl(void *, s32, s32, s16, s32);
void SndPlayerSetTrackPan(void **, s32, s8);
void NNS_SndPlayerSetTempoRatio(void **, u16);
void ReleaseSceneResources_021dffd4(void *);
void target_021e1684(void *);
void PositionArrangementTimelineMarkers(void *);
void DrawSceneEditTextLabels_021e1df0(void *);
void SetPreviewPlaybackTimedAnimation(void *);
void UpdatePreviewTempoAnimation(void *);

void ShowSaveRestorePrompt(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r0;
    s32 temp_r2;
    s32 var_r0;
    void *temp_r1;

    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0xC690, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&SceneThunk_CallMember38Virtual08_021e3440, s32 *, 0x40);
        point.y = M2C_FIELD(&SceneThunk_CallMember38Virtual08_021e3440, s32 *, 0x44) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xC744)) = point;
    }
    temp_r1 = VOL_FIELD(arg0, void **, 0x10);
    temp_r0 = VOL_FIELD(temp_r1, s32 *, 0x6C) - 1;
    if (temp_r0 >= 0) {
        var_r0 = VOL_FIELD((temp_r1 + (temp_r0 * 4)), s32 *, 0x4C);
    } else {
        var_r0 = -1;
    }
    if (var_r0 != 3) {
        ResetMenuSoundState(&target_020ca010, 0x10);
    }
    VOL_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}
