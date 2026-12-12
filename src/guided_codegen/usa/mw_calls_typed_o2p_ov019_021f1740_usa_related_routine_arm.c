/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawAnimationSlotObjectName ov019_021f1740_usa_related_routine
#define IsObjectSlotUsed target_02030964
#define ClearObjectNameEntry target_02030f94
#define DrawSpriteText_020376c4 target_020376c4
#define GetRuleDescriptionMessage target_021f3ae0
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
#define GetTouchYRelative_021f0b50 target_021f0b50
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define GetSpriteTileNumber target_0200aa84
#define HasTextMarker target_0200b618
#define CountActiveRuleEntries_0202dde8 target_0202dde8
#define CountActiveRuleEntries target_0202de40
#define CountPackedEntries target_0202de9c
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectAnimationByte16 target_02031458
#define PlaySoundById target_0208e930
#define DrawCommandDescription target_021f4abc
#define DrawRuleParameterText target_021f668c
#define GetEditorTimelineScale target_02206258
#define IsEditorFeatureUnlocked target_022063dc
#define IsEditorModeAvailable target_02206698
#define GetMessageString target_0200c3cc
#define GetTouchHistoryEntry target_02005950
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define FreeTextStringBuffer target_0200c05c
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define CopyClampedBufferRange target_01ff8488
#define DrawGlyphWithDefault target_01ff8724
#define ApplyMicrogameObjectVelocity target_01ffd0e0
#define SetMicrogameObjectPosAndUpdateOthers target_01ffd8f4
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define LoadTwoResources target_0200136c
#define PlaySoundEffect target_02005ba4
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define FillTileRect_02008ec0 target_02008ec0
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define FillTilemapSequence target_02009770
#define SetSpriteAnimationIndex target_0200aa2c
#define InitTextStringBuffer target_0200c034
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SaveWidgetPositionAndReset target_0200ee98
#define SetControlPositionAndRefresh target_0200ef44
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define UpdateEditorAnimationE8 target_02011910
#define SetEntryAnimation target_02011960
#define SetEntryAnimationIfChanged target_02011994
#define InitPreviewDescriptor target_02016854
#define DrawObjectSlotIconToCanvas target_0202cce8
#define WriteRuleBits target_0202d610
#define CallWriteRuleBits target_0202d684
#define CopyRuleEntries target_0202f5a8
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define SetRect_0203734c target_0203734c
#define ResetEditorIdleTimer target_02039d3c
#define DrawTextDefaultFont target_0208b098
#define ClampInt_021e93b8 target_021e93b8
#define PositionObjectSelectionCursor target_021e9ab0
#define ClampInt_021ea514 target_021ea514
#define ClampS16_021eb858 target_021eb858
#define SwapHalfwords_021f0844 target_021f0844
#define LoadEditorBackgrounds target_021f168c
#define DrawSpriteLabel_021f17e0 target_021f17e0
#define DrawSceneMessage_021f19e4 target_021f19e4
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define LoadEditorPromptTilemap_021f7b18 target_021f7b18
#define StartEditorObjectMotionPreview target_021f908c
#define RefreshAnimationFrameControls target_021f9654
#define RefreshEditorRangeControls target_021fb614
#define SetEditorObjectPositionClamped target_021fb9cc
#define UpdatePopupSideArrows target_021fc800
#define SnapEditorRegionToGrid target_021fd3ac
#define ResetEditorDragCursor target_022011e0
#define CloseEditorPopupWithSound target_02201864
#define DrawEditorRegionPreviewBox target_022018bc
#define ShowEditorCursorWidget target_02203568
#define PositionEditorPanel_02204278 target_02204278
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
extern M2C_UNK * GetRuleDescriptionMessage();
extern s16 GetTouchOffsetX();
extern s16 GetTouchOffsetY();
extern s16 GetTouchYRelative_021f0b50();
extern s32 RandomRangeInclusive_01ff80b4();
extern s32 GetSpriteTileNumber();
extern s32 HasTextMarker();
extern s32 CountActiveRuleEntries_0202dde8();
extern s32 CountActiveRuleEntries();
extern s32 CountPackedEntries();
extern s32 IsObjectSlotUsed();
extern s32 ClearObjectNameEntry();
extern s32 CountActiveMicrogameObjects();
extern s32 GetObjectAnimationByte16();
extern s32 PlaySoundById();
extern s32 target_021f3fd4();
extern s32 DrawCommandDescription();
extern s32 DrawRuleParameterText();
extern s32 GetEditorTimelineScale();
extern s32 IsEditorFeatureUnlocked();
extern s32 IsEditorModeAvailable();
extern s8 * GetMessageString();
extern u16 * GetTouchHistoryEntry();
extern u32 ReadRuleBits();
extern u32 ClampUnsigned_021e389c();
extern u8 target_01ffe200[];
extern u8 target_020ba9c0[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_021a0a50[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2c24[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_022089dc[];
extern u8 target_022089f0[];
extern u8 target_02208a0c[];
extern u8 target_0220b5e0[];
extern u8 target_0220d670[];
extern u8 target_0220f170[];
extern u8 target_0220f344[];
extern void * FreeTextStringBuffer();
extern void InitCanvasSurface();
extern void FillBufferRange();
extern void CopyClampedBufferRange();
extern void DrawGlyphWithDefault();
extern void target_01ffc2e4();
extern void ApplyMicrogameObjectVelocity();
extern void SetMicrogameObjectPosAndUpdateOthers();
extern void SubmitMicrogameObjectPosition();
extern void LoadTwoResources();
extern void PlaySoundEffect();
extern void ApplySpriteOnce();
extern void StopSoundHandle_02005be0();
extern void FillTileRect_02008ec0();
extern void CopyTilemapRectangle();
extern void LoadScreenTilemap();
extern void FillTilemapSequence();
extern void SetSpriteAnimationIndex();
extern void InitTextStringBuffer();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void SaveWidgetPositionAndReset();
extern void SetControlPositionAndRefresh();
extern void MoveControlToControl();
extern void MoveWidgetToAbsolutePositionAlt();
extern void UpdateEditorAnimationE8();
extern void SetEntryAnimation();
extern void SetEntryAnimationIfChanged();
extern void InitPreviewDescriptor();
extern void DrawObjectSlotIconToCanvas();
extern void WriteRuleBits();
extern void CallWriteRuleBits();
extern void CopyRuleEntries();
extern void UpdateEditorObjectAnimationRecord();
extern void SetRect_0203734c();
extern void DrawSpriteText_020376c4();
extern void ResetEditorIdleTimer();
extern void DrawTextDefaultFont();
extern void ClampInt_021e93b8();
extern void PositionObjectSelectionCursor();
extern void ClampInt_021ea514();
extern void ClampS16_021eb858();
extern void SwapHalfwords_021f0844();
extern void LoadEditorBackgrounds();
extern void DrawSpriteLabel_021f17e0();
extern void DrawSceneMessage_021f19e4();
extern void LoadEditorPanelTiles_Surface25A0();
extern void LoadEditorPanelTiles_Surface25C8();
extern void LoadEditorPromptTilemap_021f7b18();
extern void StartEditorObjectMotionPreview();
extern void RefreshAnimationFrameControls();
extern void target_021f9724();
extern void RefreshEditorRangeControls();
extern void SetEditorObjectPositionClamped();
extern void UpdatePopupSideArrows();
extern void SnapEditorRegionToGrid();
extern void ResetEditorDragCursor();
extern void CloseEditorPopupWithSound();
extern void DrawEditorRegionPreviewBox();
extern void ShowEditorCursorWidget();
extern void PositionEditorPanel_02204278();

void DrawAnimationSlotObjectName(undefined *arg0)
{
  int iVar1;
  s32 *new_var;
  undefined *arg1;
  new_var = (s32 *) target_021cb850;
  iVar1 = IsObjectSlotUsed(*new_var, *((int *) (arg0 + 0x2b814)));
  if (iVar1 == 0)
  {
    return;
  }
  arg1 = (undefined *) ClearObjectNameEntry(*new_var, *((int *) (arg0 + 0x2b814)));
  DrawSpriteText_020376c4(arg0 + 0xdf68, arg1, 0xe);
  return;
}
