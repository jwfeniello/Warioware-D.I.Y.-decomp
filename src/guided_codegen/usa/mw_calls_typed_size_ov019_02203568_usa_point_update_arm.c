/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorCursorWidget ov019_02203568_usa_point_update
#define GetEditorToolbarOffset target_02203634
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define IsSceneEnabled target_02039dbc_a1
#define ReadSignedRuleBits target_0202d6f8
#define IsEditorRuleSet target_02030ad8
#define GetObjectAnimationByte15 target_020310a4
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectAnimationByte16 target_02031458
#define GetMessageString target_0200c3cc
#define ReadRuleBits target_0202d690_a4
#define SeekControlAnimationToEnd target_0200e360
#define ClampUnsigned_021e389c target_021e389c
#define SetAnimationCallback target_0200ee5c_a3
#define SetControlPositionAndRefresh target_0200ef44_a4
#define MoveControlToControl target_0200ef78_a3
#define DrawMenuLabels_021f6c60 target_021f6c60_a4
#define DrawMenuLabels_021f6d74 target_021f6d74_a4
#define LoadEditorModePanelTilemapB target_021f7e8c_a1
#define LoadEditorModePanelTilemapC target_021f7f14_a1
#define LoadEditorTimelineTilemapA_021f82e4 target_021f82e4_a1
#define DrawSceneMessage_021f884c target_021f884c_a4
#define ShowSlidingEditorControl_022032e4 target_022032e4_a4
#define ActivateEditorPanel_02203dd0 target_02203dd0_a3
#define PositionEditorPanel_02204164 target_02204164_a2
#define PositionEditorPanel_0220421c target_0220421c_a2
#define SetEditorInputMode1 target_022043bc_a4
#define LoadTwoResources target_0200136c
#define ApplySpriteIfEnabled target_02005b84
#define LoadBackgroundDefault target_02007f08
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
#define SetAnimationActive target_0200ee2c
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
#define RefreshEditorObjectNames target_021f6e88
#define DrawMenuLabels_021f6f14 target_021f6f14
#define DrawMenuLabels_021f7084 target_021f7084
#define DrawMenuRowMessages_021f7188 target_021f7188
#define LoadEditorToolbarTilesBottom target_021f7734
#define LoadEditorRowTilesOffset30 target_021f77a8
#define LoadEditorCursorTilemap_021f7950 target_021f7950
#define DrawRuleIconSlotsTilemap target_021f7dc0
#define DrawRuleActionIconSlotsTilemap target_021f7f9c
#define LoadEditorFrameTilemap target_021f80b0
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RestoreEditorBackgroundLayers target_021f840c
#define LoadEditorRegionModeTilemap target_021f8464
#define LoadEditorMenuRowsTilemap target_021f84ec
#define UpdateObjectSelectorButtons target_021f8a94
#define StartEditorObjectMotionPreview target_021f908c
#define RefreshAnimationFrameControls target_021f9654
#define RefreshEditorRecordButtons target_021fae68
#define RefreshEditorObjectAnimationSlots target_021fb330
#define ResetEditorPanelControlVisibility target_021fc9c0
#define RefreshEditorSlotButtons target_021fccf0
#define RefreshEditorListEntryButtons target_021fd060
#define DrawEditorOptionCaption target_021fe924
#define ShowEditorActionChoiceHelp target_021ffb18
#define ShowSlidingEditorControl_022033b4 target_022033b4
#define ShowSlidingEditorControl_02203498 target_02203498
#define PositionEditorList target_02203818
#define ConfigureEditorCursor target_02203a44
#define ActivateEditorPanel_02203c30 target_02203c30
#define ActivateEditorPanel_02203ea0 target_02203ea0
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
s16  target_02203634_a3(void *, s32, s32);
s16 GetEditorToolbarOffset(void *);
s32  IsSceneEnabled(s32);
s32 ReadSignedRuleBits(s32, s32, s32);
s32 IsEditorRuleSet(s32, s32);
s32 GetObjectAnimationByte15(s32, s32, s32);
s32 CountActiveMicrogameObjects(s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 target_021f1b0c(void *, s32, s32, s32);
s8 * GetMessageString(M2C_UNK *, s32);
u32  ReadRuleBits(s32, s32, s32, s32);
u32 SeekControlAnimationToEnd(void *);
u32 target_0202d690(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void  target_0200ea20_a3(void *, s32, s32);
void  SetAnimationCallback(void *, s32, s32);
void  SetControlPositionAndRefresh(void *, s16, s16, s32);
void  MoveControlToControl(void *, void *, s32);
void  target_0200ef78_a4(void *, void *, s32, s32);
void  DrawMenuLabels_021f6c60(s32, s32, s32, s32);
void  DrawMenuLabels_021f6d74(s32, s32, s32, s32);
void  LoadEditorModePanelTilemapB(s32);
void  LoadEditorModePanelTilemapC(s32);
void  LoadEditorTimelineTilemapA_021f82e4(s32);
void  DrawSceneMessage_021f884c(void *, s32, s32, s32);
void  ShowSlidingEditorControl_022032e4(void *, void *, s32, s32);
void  ActivateEditorPanel_02203dd0(void *, s32, s32);
void  PositionEditorPanel_02204164(void *, s32);
void  PositionEditorPanel_0220421c(void *, s32);
void  SetEditorInputMode1(s32, s32, s32, s32);
void LoadTwoResources(M2C_UNK *);
void ApplySpriteIfEnabled(void *, s32);
void LoadBackgroundDefault(M2C_UNK *, s32, M2C_UNK *, s32);
void FillTilemapRange(void *, u16);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void FillTilemapSequence(void *, u32, s32, u16, u32, u32);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void target_0200ef44(void *, s16, s16);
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
void RefreshEditorObjectNames(void *);
void DrawMenuLabels_021f6f14(void *);
void DrawMenuLabels_021f7084(void *);
void DrawMenuRowMessages_021f7188(void *);
void LoadEditorToolbarTilesBottom(void *);
void LoadEditorRowTilesOffset30(void *);
void LoadEditorCursorTilemap_021f7950(void *, s32);
void DrawRuleIconSlotsTilemap(void *, s32, M2C_UNK *);
void DrawRuleActionIconSlotsTilemap(void *, s32, M2C_UNK *);
void LoadEditorFrameTilemap(void *);
void LoadEditorOptionTilemap_021f80f8(void *);
void RestoreEditorBackgroundLayers(void *);
void LoadEditorRegionModeTilemap(void *);
void LoadEditorMenuRowsTilemap(void *);
void target_021f884c(void *, s32, s32);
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
void ShowSlidingEditorControl_022033b4(void *, void *, s32, s32);
void ShowSlidingEditorControl_02203498(void *, void *, s32, s32);
void target_02203568(void *);
void PositionEditorList(void *);
void ConfigureEditorCursor(void *);
void ActivateEditorPanel_02203c30(void *);
void ActivateEditorPanel_02203ea0(void *);
void target_022043bc(void);
void SetEditorInputMode2(void);

void ShowEditorCursorWidget(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s16 temp_r2;
    s32 temp_r1;

    SetControlVisibility(arg0 + 0xD8D0, 1);
    temp_r2 = GetEditorToolbarOffset(arg0);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xD8D0, 0x100, (s32) temp_r2, 8U, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_0220b5e0, s32 *, 0x140);
        point.y = VOL_FIELD(&target_0220b5e0, s32 *, 0x144) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xD984)) = point;
    }
}
