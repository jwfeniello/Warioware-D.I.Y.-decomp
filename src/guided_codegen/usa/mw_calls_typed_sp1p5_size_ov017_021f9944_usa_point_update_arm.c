/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleGraphicsEditorButtonRestart_021f9944 ov017_021f9944_usa_point_update
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define SetSpriteAnimationIndex target_0200aa2c
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define ResetAnimationIfActive target_0200e460
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define SetModeIfChanged target_020176c4
#define ClearObjectAnimationEntry target_0203039c
#define IsObjectSlotUsed target_02030964
#define GetObjectAnimationByte target_02030fec
#define GetObjectNameString target_02031018
#define GetObjectAnimationCapacity target_02031200
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
#define CountObjectAnimations target_02031408
#define GetObjectAnimationByte16 target_02031458
#define SetTextEditorModeClamped target_0203b2b8
#define ResetTextEditorState target_0203b330
#define OpenTextInputEditor target_0203b350
#define RuntimeU32Div target_020b4174
#define DynamicCast target_020b6384
#define OpenFrameCopyGrid target_021fa038
#define OpenFrameResizeScreen target_021fa688
#define ClampS16_021faa54 target_021faa54
#define SetScrollValueBottom_021fb984 target_021fb984
#define RestoreFrameEditorPanel_021fd548 target_021fd548
#define ShowGraphicsFrameEditorPanel_021fd698 target_021fd698
#define ShowFrameResizePromptMsg0D target_021fdac4
#define ShowFrameResizePromptMsg11 target_021fdb10
#define ShowAnimationSourcePrompt target_021fdb5c
#define ShowAnimationCopyDestPrompt target_021fdba8
#define RenderResizedAnimationFrames target_021fdd2c
#define RenderResizedFramePreview_021fde64 target_021fde64
#define RefreshObjectSlotIcons target_021fdf0c
#define UpdateSecondaryControlPair target_021fe008
#define RefreshObjectAnimationPreviews target_021fe09c
#define DrawObjectFrameTilePreview target_021fe128
#define DrawFrameEditorObjectName target_021fe188
#define LoadAnimationSourceScreen target_021fe200
#define LoadFrameResizeScreen target_021fe324
#define RefreshObjectAnimationControls target_021fe5a8
#define RefreshEditorObjectSlotList target_021fe8a8
#define OpenAnimationSourcePanel target_021fe98c
#define ArrangeEditorFramePreviews target_021fe9f0
#define UpdateEditorCopyCapacity target_021feef0
#define SetGraphicsToolEnabled target_021fefa4
#define SetFrameEditorPanelCallback target_021ff044
#define UpdateCounterDisplay target_021ff0c4
#define SetFrameCopySprite_021ff414 target_021ff414
#define ShowObjectAnimationFrames target_021ff4e0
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
extern M2C_UNK target_020c975c;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02205524;
extern s32 PlaySoundEffect();
extern s32 ApplySpriteOnce();
extern s32 StopSoundHandle_02005be0();
extern s32 SetSpriteAnimationIndex();
extern s32 GetMessageString();
extern s32 SeekControlAnimationToEnd();
extern s32 ResetAnimationIfActive();
extern s32 EnableButtonAndRefresh();
extern s32 CloseControlIfOpen();
extern s32 SetControlVisibility();
extern s32 SetAnimationActive();
extern s32 SetAnimationCallback();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 MoveSpriteToObjectPos();
extern s32 RestartControlAnimation();
extern s32 SetEntryAnimation();
extern s32 ShowControlWithParams();
extern s32 SetModeIfChanged();
extern s32 target_0202f5e8();
extern s32 ClearObjectAnimationEntry();
extern s32 IsObjectSlotUsed();
extern s32 GetObjectAnimationByte();
extern s32 GetObjectNameString();
extern s32 GetObjectAnimationCapacity();
extern s32 GetObjectFrameTileCount();
extern s32 GetFreeObjectTileCount();
extern s32 CountObjectAnimations();
extern s32 GetObjectAnimationByte16();
extern s32 ActivateButtonAndPlaySound();
extern s32 SetTextEditorModeClamped();
extern s32 ResetTextEditorState();
extern s32 OpenTextInputEditor();
extern s32 RuntimeU32Div();
extern s32 DynamicCast();
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2ba0;
extern s32 target_021a2ba4;
extern s32 target_021a2c64;
extern s32 target_021cb850;
extern s32 OpenFrameCopyGrid();
extern s32 OpenFrameResizeScreen();
extern s32 ClampS16_021faa54();
extern s32 SetScrollValueBottom_021fb984();
extern s32 RestoreFrameEditorPanel_021fd548();
extern s32 ShowGraphicsFrameEditorPanel_021fd698();
extern s32 ShowFrameResizePromptMsg0D();
extern s32 ShowFrameResizePromptMsg11();
extern s32 ShowAnimationSourcePrompt();
extern s32 ShowAnimationCopyDestPrompt();
extern s32 RenderResizedAnimationFrames();
extern s32 RenderResizedFramePreview_021fde64();
extern s32 RefreshObjectSlotIcons();
extern s32 UpdateSecondaryControlPair();
extern s32 RefreshObjectAnimationPreviews();
extern s32 DrawObjectFrameTilePreview();
extern s32 DrawFrameEditorObjectName();
extern s32 LoadAnimationSourceScreen();
extern s32 LoadFrameResizeScreen();
extern s32 RefreshObjectAnimationControls();
extern s32 RefreshEditorObjectSlotList();
extern s32 OpenAnimationSourcePanel();
extern s32 ArrangeEditorFramePreviews();
extern s32 UpdateEditorCopyCapacity();
extern s32 SetGraphicsToolEnabled();
extern s32 SetFrameEditorPanelCallback();
extern s32 UpdateCounterDisplay();
extern s32 SetFrameCopySprite_021ff414();
extern s32 ShowObjectAnimationFrames();
extern u64 target_020b4174_pair();

void HandleGraphicsEditorButtonRestart_021f9944(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    target_021a2ba0 = VOL_FIELD(arg0, s32 *, 0xFBD0);
    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    VOL_FIELD(arg0, u8 *, 0x277C) = (u8) (VOL_FIELD(arg0, u8 *, 0x277C) & ~1);
    VOL_FIELD(arg0, u8 *, 0x28EC) = (u8) (VOL_FIELD(arg0, u8 *, 0x28EC) & ~1);
    VOL_FIELD(arg0, u8 *, 0x2BCC) = (u8) (VOL_FIELD(arg0, u8 *, 0x2BCC) & ~1);
    VOL_FIELD(arg0, u8 *, 0x2D3C) = (u8) (VOL_FIELD(arg0, u8 *, 0x2D3C) & ~1);
    VOL_FIELD(arg0, u8 *, 0x318C) = (u8) ((VOL_FIELD(arg0, u8 *, 0x318C) & ~1) | 1);
    VOL_FIELD(arg0, u8 *, 0x32FC) = (u8) ((VOL_FIELD(arg0, u8 *, 0x32FC) & ~1) | 1);
    VOL_FIELD(arg0, u8 *, 0x346C) = (u8) (VOL_FIELD(arg0, u8 *, 0x346C) & ~1);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xA918, 0x48, 0, 8U, (u8) outgoing_0);
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    RestartControlAnimation(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02205524, s32 *, 0x238);
        point.y = VOL_FIELD(&target_02205524, s32 *, 0x23C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
}
