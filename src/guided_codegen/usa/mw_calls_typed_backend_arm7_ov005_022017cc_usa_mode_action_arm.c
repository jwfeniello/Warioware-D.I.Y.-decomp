/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearGlobalFlagD3AndCall ov005_022017cc_usa_mode_action
#define HideTransferPromptControls target_020387d4
#define IsChannelIdle target_0201dc28
#define AllocateSceneMemory target_02027ae0
#define FreeSceneMemory target_02027b5c
#define UpdatePreviewWorker target_0202c054
#define IsSaveRecordMatch target_02040094
#define NormalizeTransferMode target_0220247c
#define GetMessageString target_0200c3cc
#define DestructImageBufferC target_02008c44
#define GetChannelBuffer target_0201eb90
#define ReleaseImageBuffer target_01ff8364
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define PlaySoundEffect target_02005ba4
#define ConstructSceneControlBase target_02008c18
#define ReleaseTileBuffer target_02008dec
#define LoadTileResourceAt target_02008fac
#define CopyTilemap target_02008fe0
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimationIndex target_0200aa2c
#define FreeResourceSlot target_0200c390
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define MoveSpriteToObjectPos target_0200f144
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define OpenFileOrPanic target_02018384
#define InitDefaultChannelConfig target_0201d7d0
#define SelectChannelTransferSize target_0201d820
#define StoreWordPairAt4 target_0201d94c
#define AllocChannelBuffers target_0201d954
#define DrainChannelAndReset target_0201db08
#define RequestChannelTransitionIfIdle target_0201dba4
#define OpenRecordEntry target_0202bff0
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawEditorPromptBackground target_02038ca0
#define ReleaseWidgetBuffers target_0203b2e8
#define LayoutKeyboardTextControls target_020422a8
#define CopyRecordPreviewTiles target_02042790
#define SetMenuMessageTextExpanded target_02043ae4
#define StartRecordPanelSlide target_021e2464
#define RefreshSelectedRecordPreview target_021e2d8c
#define FocusSelectedRecordSlot target_021e3118
#define DrawRecordSlotEntry target_021e3244
#define DrawTransferMessageText target_021e452c
#define LoadObjectPreviewFrames target_021e7208
#define DrawCreationModeBackgrounds target_021e787c
#define RefreshCreationModeStatusDisplay target_021e7c8c
#define UpdateObjectCapacityIndicator target_021e9488
#define DrawTransferModeTilemap target_021fb9c4
#define ToggleTransferPanelLayout target_021fd248
#define ReleaseTransferLists target_021fd420
#define ShowTransferChoiceWidgets_021fd478 target_021fd478
#define ResetTransferWidgets4At94AC target_021fdb18
#define SetTransferSlotEnabled target_0220185c
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSelectionControlVisibility target_02201cac
#define SetTransferSelectionPreview target_02201e48
#define LoadTransferSelectionPreview target_02202018
#define OpenTransferRecordEntryPreview target_022021d4
#define SetTransferWidgetAnimations target_022025a8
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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern s32 IsChannelIdle();
extern s32 AllocateSceneMemory();
extern s32 FreeSceneMemory();
extern s32 UpdatePreviewWorker();
extern s32 IsSaveRecordMatch();
extern s32 NormalizeTransferMode();
extern s8 * GetMessageString();
extern u8 target_0219f010[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021a2760[];
extern u8 target_021a2b34[];
extern u8 target_021a2bec[];
extern u8 target_021a2c24[];
extern u8 target_021a2c34[];
extern u8 target_021a2c98[];
extern u8 target_021a2ca8[];
extern u8 target_021a2d24[];
extern u8 target_021a2d5f[];
extern u8 target_021a5955[];
extern u8 target_021a5d24[];
extern u8 target_021cad24[];
extern u8 target_021e63a4[];
extern u8 target_021e6434[];
extern u8 target_021e6514[];
extern u8 target_021ea1a8[];
extern u8 target_021ecd00[];
extern u8 target_022055f8[];
extern u8 target_022084dc[];
extern void * DestructImageBufferC();
extern void * GetChannelBuffer();
extern void ReleaseImageBuffer();
extern void LoadTwoResources();
extern void FreeHeapLocked();
extern void PlaySoundEffect();
extern void ConstructSceneControlBase();
extern void ReleaseTileBuffer();
extern void LoadTileResourceAt();
extern void CopyTilemap();
extern void LoadScreenTilemap();
extern void SetSpriteAnimationIndex();
extern void FreeResourceSlot();
extern void EnableButtonAndRefresh();
extern void CloseControlIfOpen();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void SetControlPositionAndRefresh();
extern void MoveControlToControl();
extern void MoveWidgetToAbsolutePositionAlt();
extern void MoveSpriteToObjectPos();
extern void RestartControlAnimation();
extern void SetEntryAnimation();
extern void OpenFileOrPanic();
extern void InitDefaultChannelConfig();
extern void SelectChannelTransferSize();
extern void StoreWordPairAt4();
extern void AllocChannelBuffers();
extern void DrainChannelAndReset();
extern void RequestChannelTransitionIfIdle();
extern void OpenRecordEntry();
extern void DestroySceneWidgetResources();
extern void ActivateButtonAndPlaySound();
extern void HideTransferPromptControls();
extern void DrawEditorPromptBackground();
extern void ReleaseWidgetBuffers();
extern void LayoutKeyboardTextControls();
extern void CopyRecordPreviewTiles();
extern void SetMenuMessageTextExpanded();
extern void StartRecordPanelSlide();
extern void RefreshSelectedRecordPreview();
extern void FocusSelectedRecordSlot();
extern void DrawRecordSlotEntry();
extern void DrawTransferMessageText();
extern void LoadObjectPreviewFrames();
extern void DrawCreationModeBackgrounds();
extern void RefreshCreationModeStatusDisplay();
extern void target_021e896c();
extern void UpdateObjectCapacityIndicator();
extern void DrawTransferModeTilemap();
extern void ToggleTransferPanelLayout();
extern void ReleaseTransferLists();
extern void ShowTransferChoiceWidgets_021fd478();
extern void ResetTransferWidgets4At94AC();
extern void SetTransferSlotEnabled();
extern void RefreshTransferPanelEntrySprites();
extern void SetTransferPromptEnabled();
extern void SetTransferSelectionControlVisibility();
extern void SetTransferSelectionPreview();
extern void LoadTransferSelectionPreview();
extern void OpenTransferRecordEntryPreview();
extern void SetTransferWidgetAnimations();

void ClearGlobalFlagD3AndCall(undefined * slot_0)

{

  
  (*(u8 *)(target_0219f010+0xd3)) = 0;
  HideTransferPromptControls(slot_0);
  return;
}
