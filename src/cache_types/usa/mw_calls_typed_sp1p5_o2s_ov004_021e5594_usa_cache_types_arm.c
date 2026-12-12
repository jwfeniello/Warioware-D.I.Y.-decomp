/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuButtonAction ov004_021e5594_usa_cache_types
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
#define ReplaceTransferPromptIfFlagged target_021ee398
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define GetSpriteShapeSizeIndex target_02007eb0
#define CountMenuStorageEntries target_0202a29c
#define HasStorageNotification target_0202a328
#define _s32_div_f target_020b3f68
#define GetMessageString target_0200c3cc
#define GetMenuSlotStatePrimary target_0202a4d8
#define ReleaseImageBuffer target_01ff8364
#define CopySurfacePixelRegion target_01ff84c8
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define FreeDynamicBuffer target_020079c0
#define SetupSpriteWithResource target_02007a40
#define ReleaseTileBuffer target_02008dec
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define FillTileGrid target_020095d4
#define FreeResourceSlot target_0200c390
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ShowControlWithParams target_02012198
#define OpenRecordEntry target_0202bff0
#define DestroySceneWidgetResources target_02035ad4
#define HideTransferPromptControls target_020387d4
#define ReleaseWidgetBuffers target_0203b2e8
#define SetMenuMessageTextExpanded target_02043ae4
#define ReleaseSceneImageBuffer target_021de6b0
#define DrawCenteredTextPanel target_021de738
#define DrawCachedRowLabel target_021de8ec
#define DrawCenteredLabel target_021dea48
#define DrawCachedSpriteLabel target_021deb3c
#define SetBlendParams target_021ded94
#define InitMenuScene target_021dfe7c
#define SetSelectedItemFlag target_021e4c04
#define SetMenuRecordButtonState target_021e4eb4
#define AnimateModeSelectionWidget target_021e4f64
#define PositionMenuListCursor target_021e634c
#define OpenSceneActionPrompt_021e6848 target_021e6848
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
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a2cd4;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ea6cc;
extern M2C_UNK target_021ea6dc;
extern M2C_UNK target_021ea6fc;
extern M2C_UNK target_021ea77c;
extern M2C_UNK target_021eb480;
extern M2C_UNK ReplaceTransferPromptIfFlagged;
extern s16 target_021a2b76;
extern s32 target_021a2760;
extern s32 target_021a2d24;
extern s32 target_021b5d24;
extern s32 target_021f0db8;
extern u64 target_020b3f68_pair();
extern u8 target_021a2b5c;
extern u8 target_021a2b5d;
extern u8 target_021a2b62;
extern u8 target_021a2b71;
extern u8 target_021a2b73;
s16 GetSceneSelectionIndex_021ea4b8(void *, u8);
s16 GetSceneSelectionIndex_021ea560(void *, u8);
s32 GetSpriteShapeSizeIndex(s32);
s32 CountMenuStorageEntries(M2C_UNK *, s32);
s32 HasStorageNotification(void *);
s32 _s32_div_f(s32, s32);
s8 * GetMessageString(M2C_UNK *, s32);
u8 GetMenuSlotStatePrimary(M2C_UNK *, s32, s32);
void ReleaseImageBuffer(void *);
void CopySurfacePixelRegion(void *, s32, s32, u32, u32, void *, s32, s32);
void QueueCanvasToVramDmaCopy(void *, s32, s32, s32, s32);
void LoadTwoResources(M2C_UNK *);
void FreeHeapLocked(void);
void FreeDynamicBuffer(void *);
void SetupSpriteWithResource(void *, s32, void *, s32, s32);
void ReleaseTileBuffer(void *);
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void FillTileGrid(void *, s32);
void FreeResourceSlot(M2C_UNK *, s32);
void UpdateAnimationTimer(void *);
void PushControlAnimationKeyframe(void *, s32);
void SetWidgetPosition(void *, s16, s16);
void SetControlVisibility(void *, s32);
void MoveControlToControl(void *, void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void OpenRecordEntry(s32 *, M2C_UNK *, s32, s32, s32);
void DestroySceneWidgetResources(void);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void HideTransferPromptControls(void);
void ReleaseWidgetBuffers(void *);
void SetMenuMessageTextExpanded(void *, s32);
void ReleaseSceneImageBuffer(s32);
void DrawCenteredTextPanel(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void DrawCachedRowLabel(void *, s32, s32, s32, s32, s32, s32, s32);
void DrawCenteredLabel(void *, s32, s32);
void DrawCachedSpriteLabel(void *, s32, void *, s32, s32, s32);
void SetBlendParams(void *, s32, s32);
void InitMenuScene(void *);
void SetSelectedItemFlag(void *, s16);
void SetMenuRecordButtonState(void *, s32, u16, s32, u8);
void AnimateModeSelectionWidget(void *, s32);
void PositionMenuListCursor(void *, s16);
void OpenSceneActionPrompt_021e6848(void *);

void HandleMenuButtonAction(void *arg0, u8 arg1) {
    switch (arg1) {
case 0:
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16240, 0U, 1, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x163B0, 0U, 0, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16520, 0U, 0, 0);
        PushControlAnimationKeyframe(arg0 + 0x16264, 3);
        UpdateAnimationTimer(arg0 + 0x163D4);
        SetWidgetPosition(arg0 + 0x163B0, 0, 0);
        UpdateAnimationTimer(arg0 + 0x16544);
        SetWidgetPosition(arg0 + 0x16520, 0, 0);
        break;

case 1:
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16240, 0U, 0, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x163B0, 0U, 1, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16520, 0U, 0, 0);
        UpdateAnimationTimer(arg0 + 0x16264);
        SetWidgetPosition(arg0 + 0x16240, 0, 0);
        PushControlAnimationKeyframe(arg0 + 0x163D4, 3);
        UpdateAnimationTimer(arg0 + 0x16544);
        SetWidgetPosition(arg0 + 0x16520, 0, 0);
        break;

case 2:
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16240, 0U, 0, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x163B0, 0U, 0, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16520, 0U, 1, 0);
        UpdateAnimationTimer(arg0 + 0x16264);
        SetWidgetPosition(arg0 + 0x16240, 0, 0);
        UpdateAnimationTimer(arg0 + 0x163D4);
        SetWidgetPosition(arg0 + 0x163B0, 0, 0);
        PushControlAnimationKeyframe(arg0 + 0x16544, 3);
        break;
}
}
