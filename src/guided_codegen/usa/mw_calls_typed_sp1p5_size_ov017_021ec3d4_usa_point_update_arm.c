/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFadeAndSetCursor_021ec3d4 ov017_021ec3d4_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define WritePackedTileRegion target_01ff8bc4
#define PlaySoundEffect target_02005ba4
#define GetMessageString target_0200c3cc
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define MoveSpriteToObjectPos target_0200f144
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define CopyCanvasLayerBuffer target_02012c1c
#define FillCanvasRectangle target_02013a84
#define SetupSpriteTileOffset target_02016860
#define GetObjectAnimationByte target_02030fec
#define GetObjectAnimationByte16 target_02031458
#define GetObjectFrameTiles_02031498 target_02031498
#define AnimatePromptTextFromTable target_02037cf8
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define DrawEditorPromptBackground target_02038ca0
#define SetPromptTextImmediate target_02039814
#define SumAnimFrameDurations target_0204f2b4
#define GetArrayElement16 target_02088374
#define WrapValueToRange target_021e98b0
#define ToggleBackgroundLayerButton target_021eb2c0
#define ToggleFrameOverlayButton target_021eb38c
#define ClosePromptAndRestoreState target_021eca38
#define RefreshGraphicsEditorState target_021eca68
#define OpenEditorSubPanelForMode target_021eeca0
#define BuildRotatedStampImage target_021f0180
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define SaveCanvasUndoSnapshot target_021f1a80
#define CommitCanvasRectFill target_021f1d0c
#define ApplyGraphicsSelection target_021f1dd4
#define DrawSelectedObjectName_021f29d0 target_021f29d0
#define DrawEditorBackgroundTiles target_021f2b74
#define DrawSelectionFrame target_021f2d0c
#define PlayGraphicsEditorChangeSound target_021f3434
#define SetZoomLevelIcon target_021f3518
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
#define PositionGraphicsToolCursor_021f3650 target_021f3650
#define PositionGraphicsToolCursor_021f36b8 target_021f36b8
#define UpdateGraphicsToolFrame target_021f388c
#define UpdateGraphicsMenuObjects target_021f3ae8
#define UpdateToggleButtonFrame1DDFC target_021f4250
#define UpdateToggleButtonFrame1DE2C target_021f429c
#define UpdateToggleButtonFrame1DE18 target_021f42e8
#define RefreshGraphicsFramePreviews target_021f489c
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define GetGraphicsToolPaletteOffset target_021f5de8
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
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02202600;
extern s32 WritePackedTileRegion();
extern s32 PlaySoundEffect();
extern s32 GetMessageString();
extern s32 StartWidgetMotion();
extern s32 UpdateAnimationTimer();
extern s32 SetControlVisibility();
extern s32 SetAnimationActive();
extern s32 MoveControlToControl();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 MoveSpriteToObjectPos();
extern s32 RestartControlAnimation();
extern s32 SetEntryAnimation();
extern s32 ShowControlWithParams();
extern s32 CopyCanvasLayerBuffer();
extern s32 FillCanvasRectangle();
extern s32 SetupSpriteTileOffset();
extern s32 GetObjectAnimationByte();
extern s32 GetObjectAnimationByte16();
extern s32 GetObjectFrameTiles_02031498();
extern s32 ActivateButtonAndPlaySound();
extern s32 AnimatePromptTextFromTable();
extern s32 ConfigurePromptActions_02038290();
extern s32 SizePromptToText();
extern s32 DrawEditorPromptBackground();
extern s32 SetPromptTextImmediate();
extern s32 SumAnimFrameDurations();
extern s32 GetArrayElement16();
extern s32 target_021a2bcc;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
extern s32 target_021cb850;
extern s32 WrapValueToRange();
extern s32 ToggleBackgroundLayerButton();
extern s32 ToggleFrameOverlayButton();
extern s32 ClosePromptAndRestoreState();
extern s32 RefreshGraphicsEditorState();
extern s32 OpenEditorSubPanelForMode();
extern s32 target_021efc38();
extern s32 BuildRotatedStampImage();
extern s32 target_021f0d50();
extern s32 ClampCanvasScrollAndUpdateArrows();
extern s32 SaveCanvasUndoSnapshot();
extern s32 CommitCanvasRectFill();
extern s32 ApplyGraphicsSelection();
extern s32 DrawSelectedObjectName_021f29d0();
extern s32 DrawEditorBackgroundTiles();
extern s32 DrawSelectionFrame();
extern s32 target_021f311c();
extern s32 PlayGraphicsEditorChangeSound();
extern s32 SetZoomLevelIcon();
extern s32 PositionGraphicsToolCursor_021f35e0();
extern s32 PositionGraphicsToolCursor_021f3650();
extern s32 PositionGraphicsToolCursor_021f36b8();
extern s32 UpdateGraphicsToolFrame();
extern s32 UpdateGraphicsMenuObjects();
extern s32 UpdateToggleButtonFrame1DDFC();
extern s32 UpdateToggleButtonFrame1DE2C();
extern s32 UpdateToggleButtonFrame1DE18();
extern s32 RefreshGraphicsFramePreviews();
extern s32 FinishGraphicsToolStep_021f4ea4();
extern s32 GetGraphicsToolPaletteOffset();

void StartFadeAndSetCursor_021ec3d4(void *arg0, void *arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x1BE28), 2, 0x10, 0x10, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02202600, s32 *, 0x110);
        point.y = VOL_FIELD(&target_02202600, s32 *, 0x114) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1BEDC)) = point;
    }
}
