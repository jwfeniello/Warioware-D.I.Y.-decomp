/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorObjectSlotPanel ov019_02202c3c_usa_object_argument
#define SetAnimationActive target_0200ee2c
#define LoadBackgroundDefault target_02007f08
#define IsEditorRuleSet target_02030ad8
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define DrawMenuRowMessages_021f7188 target_021f7188
#define LoadEditorToolbarTilesBottom target_021f7734
#define LoadEditorRowTilesOffset30 target_021f77a8
#define LoadEditorMenuRowsTilemap target_021f84ec
#define RefreshEditorSlotButtons target_021fccf0
#define ShowSlidingEditorControl_02203498 target_02203498
#define SetEditorInputMode1 target_022043bc
#define GetEditorToolbarOffset target_02203634
#define ReadSignedRuleBits target_0202d6f8
#define GetObjectAnimationByte15 target_020310a4
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectAnimationByte16 target_02031458
#define IsSceneEnabled target_02039dbc
#define GetMessageString target_0200c3cc
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ApplySpriteIfEnabled target_02005b84
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define SetAnimationCallback target_0200ee5c
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetSpriteTileOffsetForEngine target_020168f8
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define SetEditorListControlsVisibility target_02034430
#define SetAllObjectsField target_02034460
#define DrawEditorPromptBackground target_02038ca0
#define NNS_SndPlayerSetVolume target_0208c368
#define HideInactiveEditorPanel target_021e9ca4
#define LoadEditorBackgrounds target_021f168c
#define DrawObjectAnimationName target_021f1790
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define DrawMenuLabels_021f6c60 target_021f6c60
#define DrawMenuLabels_021f6d74 target_021f6d74
#define RefreshEditorObjectNames target_021f6e88
#define DrawMenuLabels_021f6f14 target_021f6f14
#define DrawMenuLabels_021f7084 target_021f7084
#define LoadEditorCursorTilemap_021f7950 target_021f7950
#define DrawRuleIconSlotsTilemap target_021f7dc0
#define LoadEditorModePanelTilemapB target_021f7e8c
#define LoadEditorModePanelTilemapC target_021f7f14
#define DrawRuleActionIconSlotsTilemap target_021f7f9c
#define LoadEditorFrameTilemap target_021f80b0
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define LoadEditorTimelineTilemapA_021f82e4 target_021f82e4
#define RestoreEditorBackgroundLayers target_021f840c
#define LoadEditorRegionModeTilemap target_021f8464
#define UpdateObjectSelectorButtons target_021f8a94
#define StartEditorObjectMotionPreview target_021f908c
#define RefreshAnimationFrameControls target_021f9654
#define RefreshEditorRecordButtons target_021fae68
#define RefreshEditorObjectAnimationSlots target_021fb330
#define ResetEditorPanelControlVisibility target_021fc9c0
#define RefreshEditorListEntryButtons target_021fd060
#define DrawEditorOptionCaption target_021fe924
#define ShowEditorActionChoiceHelp target_021ffb18
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ShowSlidingEditorControl_022033b4 target_022033b4
#define ShowEditorCursorWidget target_02203568
#define PositionEditorList target_02203818
#define ConfigureEditorCursor target_02203a44
#define ActivateEditorPanel_02203c30 target_02203c30
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define ActivateEditorPanel_02203ea0 target_02203ea0
#define PositionEditorPanel_02204164 target_02204164
#define PositionEditorPanel_0220421c target_0220421c
#define SetEditorInputMode2 target_02204418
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
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_0220b5e0;
extern s32 target_021a0a6c;
extern s32 target_021a2760;
extern s32 target_0220f170;
extern s32 target_0220f31c;
extern s32 target_0220f328;
extern s32 target_0220f444;
s16 GetEditorToolbarOffset(void *);
s32 ReadSignedRuleBits(s32, s32, s32);
s32 IsEditorRuleSet(s32, s32);
s32 GetObjectAnimationByte15(s32, s32, s32);
s32 CountActiveMicrogameObjects(s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 IsSceneEnabled(void);
s32 target_021f1b0c(void *, s32, s32, s32);
s8 * GetMessageString(M2C_UNK *, s32);
u32 SeekControlAnimationToEnd(void *);
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void LoadTwoResources(M2C_UNK *);
void ApplySpriteIfEnabled(void *, s32);
void LoadBackgroundDefault(M2C_UNK *, s32, M2C_UNK *, s32);
void FillTilemapRange(void *, u16);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void SetAnimationCallback(void *, s32, s32, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void MoveControlToControl(void *, void *);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void GetSpriteTileOffsetForEngine(void *);
void UpdateEditorObjectAnimationRecord(void *, s32, s32);
void SetEditorListControlsVisibility(void *, s32);
void SetAllObjectsField(s32, s16);
void DrawEditorPromptBackground(void *, void *, s32);
void NNS_SndPlayerSetVolume(void **, s8);
void HideInactiveEditorPanel(void *);
void LoadEditorBackgrounds(void *, s32);
void DrawObjectAnimationName(void *, s32, u32);
void target_021f33e4(void *, s32, s32, s32);
void LoadEditorPanelTiles_Surface25A0(void *, s32, s32, s32, s32);
void DrawMenuLabels_021f6c60(s32, s32, s32);
void DrawMenuLabels_021f6d74(s32, s32, s32);
void RefreshEditorObjectNames(void *);
void DrawMenuLabels_021f6f14(void *);
void DrawMenuLabels_021f7084(void *);
void DrawMenuRowMessages_021f7188(void *);
void LoadEditorToolbarTilesBottom(void *);
void LoadEditorRowTilesOffset30(void *);
void LoadEditorCursorTilemap_021f7950(void *, s32);
void DrawRuleIconSlotsTilemap(void *, s32, M2C_UNK *);
void LoadEditorModePanelTilemapB(void);
void LoadEditorModePanelTilemapC(void);
void DrawRuleActionIconSlotsTilemap(void *, s32, M2C_UNK *);
void LoadEditorFrameTilemap(void *);
void LoadEditorOptionTilemap_021f80f8(void *);
void LoadEditorTimelineTilemapA_021f82e4(void);
void RestoreEditorBackgroundLayers(void *);
void LoadEditorRegionModeTilemap(void *);
void LoadEditorMenuRowsTilemap(void *);
void UpdateObjectSelectorButtons(void *, s32, s32, s32, s32, s32, s32);
void StartEditorObjectMotionPreview(void *);
void RefreshAnimationFrameControls(void *);
void RefreshEditorRecordButtons(void *);
void RefreshEditorObjectAnimationSlots(void *);
void target_021fbc8c(void *, s32, s32);
void ResetEditorPanelControlVisibility(void *);
void RefreshEditorSlotButtons(void *);
void RefreshEditorListEntryButtons(void *);
void target_021fe774(void *);
void DrawEditorOptionCaption(void *, s32);
void ShowEditorActionChoiceHelp(void *, s32);
void ShowSlidingEditorControl_022032e4(void *, void *, s32);
void ShowSlidingEditorControl_022033b4(void *, void *, s32, s32);
void ShowSlidingEditorControl_02203498(void *, void *, s32, s32);
void ShowEditorCursorWidget(void *);
void PositionEditorList(void *);
void ConfigureEditorCursor(void *);
void ActivateEditorPanel_02203c30(void *);
void ActivateEditorPanel_02203dd0(void *);
void ActivateEditorPanel_02203ea0(void *);
void PositionEditorPanel_02204164(void *);
void PositionEditorPanel_0220421c(void *, s32, s32);
void SetEditorInputMode1();
void SetEditorInputMode2(void);

void OpenEditorObjectSlotPanel(void *arg0, s32 arg1) {
    s32 temp_r2;

    M2C_FIELD(arg0, s32 *, 0x2B808) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B850) = 0;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    SetEditorInputMode1(arg0);
    SetControlVisibility(arg0 + 0x15158, 1);
    temp_r2 = (M2C_FIELD(arg0, s32 *, 0x2B76C) * 0x170) + (s32) (arg0 + 0x148B8);
    SetControlPositionAndRefresh(arg0 + 0x15158, M2C_FIELD(temp_r2, s16 *, 0x14), M2C_FIELD(temp_r2, s16 *, 0x16));
    ShowSlidingEditorControl_02203498(arg0, arg0 + 0x147E0, arg1, 1);
    SetAnimationActive(arg0 + 0x2DA8, 1);
    SetAnimationActive(arg0 + 0x2F18, IsEditorRuleSet(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B76C)));
    SetAnimationActive(arg0 + 0x3088, 0);
    SetAnimationActive(arg0 + 0x37B8, 0);
    SetAnimationActive(arg0 + 0x3A98, 0);
    SetAnimationActive(arg0 + 0x4058, 0);
    SetAnimationActive(arg0 + 0x41C8, 0);
    SetAnimationActive(arg0 + 0x4338, 0);
    SetAnimationActive(arg0 + 0x44A8, 0);
    SetAnimationActive(arg0 + 0x5308, 0);
    SetAnimationActive(arg0 + 0x5478, 0);
    SeekControlAnimationToEnd(arg0 + 0x4058);
    SetAnimationActive(arg0 + 0x4BD8, 0);
    SetAnimationActive(arg0 + 0x4D48, 0);
    SetAnimationActive(arg0 + 0x4EB8, 0);
    LoadTwoResources(&target_0220f170);
    LoadBackgroundDefault(&target_021a0a6c, 0x34, &target_0220f31c, 0);
    LoadBackgroundDefault(&target_021a0a6c, 0x18, &target_0220f328, 0);
    DrawMenuRowMessages_021f7188(arg0);
    LoadEditorToolbarTilesBottom(arg0);
    LoadEditorRowTilesOffset30(arg0);
    LoadEditorMenuRowsTilemap(arg0);
    RefreshEditorSlotButtons(arg0);
}
