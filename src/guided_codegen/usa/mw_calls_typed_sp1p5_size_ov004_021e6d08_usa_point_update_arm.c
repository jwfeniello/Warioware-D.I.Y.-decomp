/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleSceneActionButton ov004_021e6d08_usa_point_update
#define ShowControlWithParams target_02012198
#define OpenRecordEntry target_0202bff0
#define ActivateButtonAndPlaySound target_02037bd4
#define OpenSceneActionPrompt_021e6848 target_021e6848
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define ReplaceTransferPromptIfFlagged target_021ee398
#define ReleaseImageBuffer target_01ff8364
#define CopySurfacePixelRegion target_01ff84c8
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define FreeDynamicBuffer target_020079c0
#define SetupSpriteWithResource target_02007a40
#define GetSpriteShapeSizeIndex target_02007eb0
#define ReleaseTileBuffer target_02008dec
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define FillTileGrid target_020095d4
#define SetSpriteAnimationIndex target_0200aa2c
#define FreeResourceSlot target_0200c390
#define GetMessageString target_0200c3cc
#define UpdateAnimationTimer target_0200d814
#define PushControlAnimationKeyframe target_0200d840
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define SetWidgetListVisibility target_020116a4
#define CountMenuStorageEntries target_0202a29c
#define HasStorageNotification target_0202a328
#define GetMenuSlotStatePrimary target_0202a4d8
#define DestroySceneWidgetResources target_02035ad4
#define ConfigurePromptWindow_020386ec target_020386ec
#define HideTransferPromptControls target_020387d4
#define SizePromptToText target_020388fc
#define GetScenePromptConfig target_0203a2dc
#define ReleaseWidgetBuffers target_0203b2e8
#define SetMenuMessageTextExpanded target_02043ae4
#define MathOp208f764ThenConvert target_0208f6e8
#define _s32_div_f target_020b3f68
#define ReleaseSceneImageBuffer target_021de6b0
#define DrawCenteredTextPanel target_021de738
#define DrawCachedSpriteLabel target_021deb3c
#define SetBlendParams target_021ded94
#define InitMenuScene target_021dfe7c
#define SetSelectedItemFlag target_021e4c04
#define SetMenuRecordButtonState target_021e4eb4
#define AnimateModeSelectionWidget target_021e4f64
#define HideMenuSlotControls target_021e612c
#define SetMenuZoomTransition target_021ea290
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
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a2cd4;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ea6cc;
extern M2C_UNK target_021ea6fc;
extern M2C_UNK target_021ea77c;
extern M2C_UNK target_021eb480;
extern M2C_UNK ReplaceTransferPromptIfFlagged;
extern M2C_UNK target_021f0db8;
extern s32 ReleaseImageBuffer();
extern s32 CopySurfacePixelRegion();
extern s32 QueueCanvasToVramDmaCopy();
extern s32 LoadTwoResources();
extern s32 FreeHeapLocked();
extern s32 PlaySoundEffect();
extern s32 ResetMenuSoundState();
extern s32 FreeDynamicBuffer();
extern s32 SetupSpriteWithResource();
extern s32 GetSpriteShapeSizeIndex();
extern s32 ReleaseTileBuffer();
extern s32 CopyTilemapRectangle();
extern s32 LoadScreenTilemap();
extern s32 FillTileGrid();
extern s32 SetSpriteAnimationIndex();
extern s32 FreeResourceSlot();
extern s32 GetMessageString();
extern s32 UpdateAnimationTimer();
extern s32 PushControlAnimationKeyframe();
extern s32 SetWidgetPosition();
extern s32 SetControlVisibility();
extern s32 MoveControlToControl();
extern s32 SetWidgetListVisibility();
extern s32 ShowControlWithParams();
extern s32 CountMenuStorageEntries();
extern s32 HasStorageNotification();
extern s32 GetMenuSlotStatePrimary();
extern s32 OpenRecordEntry();
extern s32 DestroySceneWidgetResources();
extern s32 ActivateButtonAndPlaySound();
extern s32 ConfigurePromptWindow_020386ec();
extern s32 HideTransferPromptControls();
extern s32 SizePromptToText();
extern s32 GetScenePromptConfig();
extern s32 ReleaseWidgetBuffers();
extern s32 SetMenuMessageTextExpanded();
extern s32 MathOp208f764ThenConvert();
extern s32 _s32_div_f();
extern s32 target_021a2760;
extern s32 ReleaseSceneImageBuffer();
extern s32 DrawCenteredTextPanel();
extern s32 DrawCachedSpriteLabel();
extern s32 SetBlendParams();
extern s32 InitMenuScene();
extern s32 SetSelectedItemFlag();
extern s32 SetMenuRecordButtonState();
extern s32 AnimateModeSelectionWidget();
extern s32 HideMenuSlotControls();
extern s32 OpenSceneActionPrompt_021e6848();
extern s32 SetMenuZoomTransition();
extern s32 GetSceneSelectionIndex_021ea560();
extern u32 target_021a2d24;
extern u64 target_020b3f68_pair();
extern u8 target_021a2b5c;
extern u8 target_021a2b5d;
extern u8 target_021a2b62;
extern u8 target_021a2b73;

void HandleSceneActionButton(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;
    s32 temp_r1;
    u8 temp_r5;

    temp_r5 = target_021a2b5d;
    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    temp_r0 = (s32) GetSceneSelectionIndex_021ea560(arg0, temp_r5);
    VOL_FIELD(&target_021cad24, s32 *, 0xB48) = temp_r0;
    outgoing_0 = temp_r0;
    OpenRecordEntry(&target_021a2d24, (s32) &target_021b5d24, 0, 6, outgoing_0);
    if (VOL_FIELD(&target_021cad24, u8 *, 0xB08) != 0) {
        OpenSceneActionPrompt_021e6848(arg0);
        return;
    }
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x239E0), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021eb480, s32 *, 0x210);
        point.y = VOL_FIELD(&target_021eb480, s32 *, 0x214) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x23A94)) = point;
    }
}
