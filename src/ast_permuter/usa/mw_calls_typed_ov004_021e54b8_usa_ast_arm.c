/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuTransitionPanelLabel ov004_021e54b8_usa_ast
#define CopyTilemapRectangle target_0200906c
#define DrawCenteredTextPanel target_021de738
#define DrawCachedSpriteLabel target_021deb3c
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetBackgroundLayerIndex target_02009c9c
#define IsStorageCategoryFull target_0202966c
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define _s32_div_f target_020b3f68
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define GetMessageString target_0200c3cc
#define GetSceneRecordProgress target_0202a4b4
#define GetMenuSlotStatePrimary target_0202a4d8
#define GetMenuSlotStateSecondary target_0202a4fc
#define UpdateMenuTextScroll target_020437b0
#define CountCompletedGroupsOfFour target_021e3e34
#define CountCompletedGroupsOfEight target_021e3ea4
#define GetSaveGroupEntry target_0202a448
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define CopySurfacePixelRegion target_01ff84c8
#define CopyTilesWithDefault target_01ff87cc
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define FreeDynamicBuffer target_020079c0
#define SetupSpriteWithResource target_02007a40
#define ReleaseTileBuffer target_02008dec
#define FillTilemapSequence target_02009770
#define SetWidgetSpritePriority target_0200a90c
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawOrientedTaggedText target_0200bf04
#define FreeResourceSlot target_0200c390
#define UpdateAnimationTimer target_0200d814
#define PushControlAnimationKeyframe target_0200d840
#define AdvanceComponentTimeIfActive target_0200df2c
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetWidgetListVisibility target_020116a4
#define SetSpriteAnimParams target_020118bc
#define ShowControlWithParams target_02012198
#define SetMenuSlotHalfword target_0202a434
#define SetSceneRecordProgress target_0202a4a0
#define SetWidgetByteA94IfPrimary target_0202a4ec
#define OpenRecordEntry target_0202bff0
#define CommitSaveWithWorkerSync target_0202c25c
#define DestroySceneWidgetResources target_02035ad4
#define SetRect_0203734c target_0203734c
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptWindow_02038514 target_02038514
#define ConfigurePromptWindow_020386ec target_020386ec
#define HideTransferPromptControls target_020387d4
#define SizePromptToText target_020388fc
#define GetScenePromptConfig target_0203a2dc
#define ReleaseWidgetBuffers target_0203b2e8
#define SetMenuMessageTextExpanded target_02043ae4
#define SetMenuControlsVisibility target_020463c0
#define DrawTextDefaultFont target_0208b098
#define MathOp208f764ThenConvert target_0208f6e8
#define LoadResourceAndBindAnimation target_021de674
#define ReleaseSceneImageBuffer target_021de6b0
#define DrawCachedRowLabel target_021de8ec
#define DrawCenteredLabel target_021dea48
#define SetBlendParams target_021ded94
#define InitMenuScene target_021dfe7c
#define RefreshMenuSceneLayoutEntries target_021e38d4
#define UpdateMenuZoomTransition target_021e45d8
#define SetSelectedItemFlag target_021e4c04
#define SetMenuRecordButtonState target_021e4eb4
#define AnimateModeSelectionWidget target_021e4f64
#define HideMenuSlotControls target_021e612c
#define PositionMenuListCursor target_021e634c
#define OpenSceneActionPrompt_021e6848 target_021e6848
#define SetMenuZoomTransition target_021ea290
#define SetSceneSettingValue_0B5A_2B7A target_021ea444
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int GetSpriteShapeSizeIndex();
extern int GetBackgroundLayerIndex();
extern int IsStorageCategoryFull();
extern int NNSi_G2dFontGetTextWidth();
extern int _s32_div_f();
extern short GetSceneSelectionIndex_021ea4b8();
extern short GetSceneSelectionIndex_021ea560();
extern signed char * GetMessageString();
extern u8 target_020ba9c0[];
extern u8 target_020c0b5a[];
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_021a0a38[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021a2760[];
extern u8 target_021a2b5c[];
extern u8 target_021a2b5d[];
extern u8 target_021a2b61[];
extern u8 target_021a2b62[];
extern u8 target_021a2b64[];
extern u8 target_021a2b69[];
extern u8 target_021a2b6c[];
extern u8 target_021a2b6d[];
extern u8 target_021a2b6f[];
extern u8 target_021a2b71[];
extern u8 target_021a2b72[];
extern u8 target_021a2b73[];
extern u8 target_021a2b76[];
extern u8 target_021a2b7a[];
extern u8 target_021a2b7c[];
extern u8 target_021a2b7e[];
extern u8 target_021a2d24[];
extern u8 target_021a4d24[];
extern u8 target_021b5d24[];
extern u8 target_021cad24[];
extern u8 target_021ea6cc[];
extern u8 target_021ea6dc[];
extern u8 target_021ea6fc[];
extern u8 target_021ea77c[];
extern u8 target_021eb480[];
extern unsigned char GetSceneRecordProgress();
extern unsigned char GetMenuSlotStatePrimary();
extern unsigned char GetMenuSlotStateSecondary();
extern unsigned char UpdateMenuTextScroll();
extern unsigned char CountCompletedGroupsOfFour();
extern unsigned char CountCompletedGroupsOfEight();
extern unsigned short GetSaveGroupEntry();
extern void InitCanvasSurface();
extern void ReleaseImageBuffer();
extern void CopySurfacePixelRegion();
extern void CopyTilesWithDefault();
extern void QueueCanvasToVramDmaCopy();
extern void FreeHeapLocked();
extern void DestructSceneBase();
extern void ApplyDisplaySettings();
extern void PlaySoundEffect();
extern void ResetMenuSoundState();
extern void FreeDynamicBuffer();
extern void SetupSpriteWithResource();
extern void ReleaseTileBuffer();
extern void CopyTilemapRectangle();
extern void FillTilemapSequence();
extern void SetWidgetSpritePriority();
extern void SetSpriteAnimationIndex();
extern void DrawOrientedTaggedText();
extern void FreeResourceSlot();
extern void UpdateAnimationTimer();
extern void PushControlAnimationKeyframe();
extern void AdvanceComponentTimeIfActive();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void SetControlPositionAndRefresh();
extern void MoveControlToControl();
extern void MoveSpriteToObjectPos();
extern void AttachChildToVector_02010eb0();
extern void SetWidgetListVisibility();
extern void SetSpriteAnimParams();
extern void ShowControlWithParams();
extern void SetMenuSlotHalfword();
extern void SetSceneRecordProgress();
extern void SetWidgetByteA94IfPrimary();
extern void OpenRecordEntry();
extern void CommitSaveWithWorkerSync();
extern void DestroySceneWidgetResources();
extern void SetRect_0203734c();
extern void ActivateButtonAndPlaySound();
extern void ConfigurePromptActions_02038290();
extern void ConfigurePromptWindow_02038514();
extern void ConfigurePromptWindow_020386ec();
extern void HideTransferPromptControls();
extern void SizePromptToText();
extern void GetScenePromptConfig();
extern void ReleaseWidgetBuffers();
extern void SetMenuMessageTextExpanded();
extern void SetMenuControlsVisibility();
extern void DrawTextDefaultFont();
extern void MathOp208f764ThenConvert();
extern void LoadResourceAndBindAnimation();
extern void ReleaseSceneImageBuffer();
extern void DrawCenteredTextPanel();
extern void DrawCachedRowLabel();
extern void DrawCenteredLabel();
extern void DrawCachedSpriteLabel();
extern void SetBlendParams();
extern void InitMenuScene();
extern void RefreshMenuSceneLayoutEntries();
extern void target_021e396c();
extern void UpdateMenuZoomTransition();
extern void target_021e4764();
extern void SetSelectedItemFlag();
extern void SetMenuRecordButtonState();
extern void AnimateModeSelectionWidget();
extern void HideMenuSlotControls();
extern void PositionMenuListCursor();
extern void OpenSceneActionPrompt_021e6848();
extern void SetMenuZoomTransition();
extern void SetSceneSettingValue_0B5A_2B7A();


void DrawMenuTransitionPanelLabel(void *a1, unsigned char a2)
{
  int v2;
  char *new_var;
  v2 = a2;
  new_var = (char *) a1;
  CopyTilemapRectangle((void *) target_021a0b34, 0, 0, 0x1Fu, 0xDu, new_var + 11584, 0, 13 * a2);
  DrawCachedSpriteLabel(new_var + 12640, 40, new_var + 95104, *((((u32 *) a1) + v2) + 2354), 0, 1);
  DrawCenteredTextPanel(new_var + 12640, 37, 896, *((((u32 *) a1) + v2) + 2357), 14, 5, 16, 7, 0, 14, 0, 2, 0, 0);
}



