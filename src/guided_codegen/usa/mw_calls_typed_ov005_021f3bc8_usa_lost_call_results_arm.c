/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessTransferEntryTilemap ov005_021f3bc8_usa_lost_call_results
#define CopyTilemapRectangle target_0200906c
#define DrawTransferRecordDates target_021f031c
#define ProcessTransferEntry target_021f0d7c
#define SetTransferWidgetPriorities target_021f3acc
#define GetTransferContext_020263b8 target_020263b8
#define GetTransferMessageBuffer target_02202524
#define Call_QueueWorkerCommand8 target_0202686c
#define _s32_div_f target_020b3f68
#define IsTransferReceiveModeActive target_021ea9f4
#define GetTransferRecordSlotAtOffset target_021f5b68
#define GetTransferRecordActionValue target_021f5cd0
#define FindLatestTransferRecordByDate target_021f60fc
#define CheckTransferPromptState target_021fc1f4
#define CheckFlag20Condition target_02202898
#define FindTransferRecordSlot target_02202ae0
#define IsTransferWidgetActive target_02202b54
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define GetTransferRecordByte target_021f5c58
#define SeekControlAnimationToEnd target_0200e360
#define GetSpriteTileIndex target_02088938
#define GetTransferRecordColumnPtr target_021f096c
#define GetTransferColumn0AC8 target_021f0ac8
#define GetTransferColumn0BBC target_021f0bbc
#define GetTransferRecordData target_021f5bb4
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationTotalDuration target_0200ac00
#define SetMessageArg target_0200c250
#define SetControlVisibility target_0200ea20
#define Transfer_Call02022294 target_020266e4
#define ConfigurePromptWindow_0203812c target_0203812c
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptWindow_02038600 target_02038600
#define ConfigurePromptWindow_020386ec target_020386ec
#define HideTransferPromptControls target_020387d4
#define SetSelectionPromptLayout target_02038880
#define ParseTransferRecordNumber target_021dea28
#define DecodeClampedDate target_021eff84
#define ClampInt_021f384c target_021f384c
#define RefreshTransferRecordDisplay target_021f3868
#define RefreshTransferRecordList target_021f43c0
#define SetTransferBrowserControlsVisibility target_021f46a4
#define SetTransferGridControlsVisible target_021f473c
#define SortAndRefreshTransferRecordColumn target_021f5310
#define SortTransferRecordsByKey target_021f543c
#define ShowTransferRecordMessage target_021f5544
#define UpdateTransferRecordDigits_021f5654 target_021f5654
#define UpdateTransferRecordDigits_021f57c4 target_021f57c4
#define DrawSceneText_021f5970 target_021f5970
#define SetTransferRecordActionButtons target_021f5a68
#define SelectTransferRecordIndex target_021f5b2c
#define SizeTransferScrollThumb target_021f6de4
#define ConfigureTransferSelectionBindings target_021f9d50
#define ConfigureTransferSceneLayers target_021fa5b0
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define ShowTransferMenuPrompt target_021fcb2c
#define SetTransferSlotEnabled target_0220185c
#define DisableAllTransferSlots target_0220193c
#define UpdateTransferChoiceWidgets target_02201a5c
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSelectionPreview target_02201e48
#define OpenTransferRecordEntryPreview target_022021d4
#define RequestTransferPreviewRefresh target_022022b0
#define HideTransferPanelControls4 target_02202574
#define SetTransferWidgetAnimations target_022025a8
#define MoveTransferPromptCursor target_022026f8
#define HideTransferPanel target_02202e40
#define SetTransferDigitEditCursor target_02202e78
#define UpdateTransferNumberWidgets target_02202f1c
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
extern int * GetTransferContext_020263b8();
extern int * GetTransferMessageBuffer();
extern int Call_QueueWorkerCommand8();
extern int _s32_div_f();
extern int IsTransferReceiveModeActive();
extern int target_021f478c();
extern int GetTransferRecordSlotAtOffset();
extern int GetTransferRecordActionValue();
extern int FindLatestTransferRecordByDate();
extern int CheckTransferPromptState();
extern int CheckFlag20Condition();
extern int FindTransferRecordSlot();
extern int IsTransferWidgetActive();
extern signed char * ExpandTextMarkers();
extern signed char * GetMessageString();
extern u8 target_020c94f4[];
extern u8 target_021a0ae4[];
extern u8 target_021a2760[];
extern u8 target_021a2b80[];
extern u8 target_021a2b90[];
extern u8 target_02203aec[];
extern u8 target_02203af8[];
extern u8 target_02204fa0[];
extern u8 target_02204fa4[];
extern u8 target_02205fa0[];
extern unsigned char GetTransferRecordByte();
extern unsigned int SeekControlAnimationToEnd();
extern unsigned int GetSpriteTileIndex();
extern void * GetTransferRecordColumnPtr();
extern void * GetTransferColumn0AC8();
extern void * GetTransferColumn0BBC();
extern void * GetTransferRecordData();
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void CopyTilemapRectangle();
extern void SetSpriteAnimationIndex();
extern void SetAnimationTotalDuration();
extern void SetMessageArg();
extern void SetControlVisibility();
extern void Transfer_Call02022294();
extern void ConfigurePromptWindow_0203812c();
extern void ConfigurePromptActions_02038290();
extern void ConfigurePromptWindow_02038600();
extern void ConfigurePromptWindow_020386ec();
extern void HideTransferPromptControls();
extern void SetSelectionPromptLayout();
extern void ParseTransferRecordNumber();
extern void DecodeClampedDate();
extern void DrawTransferRecordDates();
extern unsigned int ProcessTransferEntry();
extern void target_021f2db0();
extern void ClampInt_021f384c();
extern void RefreshTransferRecordDisplay();
extern void SetTransferWidgetPriorities();
extern void target_021f3d1c();
extern void RefreshTransferRecordList();
extern void SetTransferBrowserControlsVisibility();
extern void SetTransferGridControlsVisible();
extern void SortAndRefreshTransferRecordColumn();
extern void SortTransferRecordsByKey();
extern void ShowTransferRecordMessage();
extern void UpdateTransferRecordDigits_021f5654();
extern void UpdateTransferRecordDigits_021f57c4();
extern void DrawSceneText_021f5970();
extern void SetTransferRecordActionButtons();
extern void SelectTransferRecordIndex();
extern void SizeTransferScrollThumb();
extern void ConfigureTransferSelectionBindings();
extern void ConfigureTransferSceneLayers();
extern void ShowTransferModePanelLayout();
extern void SetTransferPromptCallback();
extern void SetTransferDialogText();
extern void ShowTransferMenuPrompt();
extern void SetTransferSlotEnabled();
extern void DisableAllTransferSlots();
extern void UpdateTransferChoiceWidgets();
extern void RefreshTransferPanelEntrySprites();
extern void SetTransferPromptEnabled();
extern void SetTransferSelectionPreview();
extern void OpenTransferRecordEntryPreview();
extern void RequestTransferPreviewRefresh();
extern void HideTransferPanelControls4();
extern void SetTransferWidgetAnimations();
extern void MoveTransferPromptCursor();
extern void HideTransferPanel();
extern void SetTransferDigitEditCursor();
extern void UpdateTransferNumberWidgets();

void  ProcessTransferEntryTilemap(void *a1)
{
  int v2; 
  int v3; 
  unsigned int v4; 

  (*(u32 *)(target_020c94f4 + 0x6c)) = 0;
  (*(u32 *)(target_020c94f4 + 0x68)) = 1;
  (*(u32 *)(target_020c94f4 + 0x64)) = 2;
  (*(u32 *)(target_020c94f4 + 0x70)) = 3;
  SetTransferWidgetPriorities(a1, 1);
  (*(u32 *)(target_020c94f4 + 0xc8)) = 0;
  CopyTilemapRectangle(((void *)target_021a0ae4), 2, 8, 0x1Cu, 0xEu, (char *)a1 + 166592, 0, 0);
  v2 = (*(u32 *)target_021a2b90);
  v3 = *(u32 *)((*(u32 *)target_021a2b90) + 3988);
  v4 = ProcessTransferEntry((int)a1, v3);
  DrawTransferRecordDates(a1, v4, (int *)(v2 + 6300 + 221 * v3), 0);
}
