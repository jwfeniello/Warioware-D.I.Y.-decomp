/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecodeClampedDate ov005_021eff84_usa_range_fields
#define GetTransferContext_020263b8 target_020263b8
#define GetTransferMessageBuffer target_02202524
#define ForwardConnectionCommand target_02026894
#define ValidateRecordChecksum target_0202d95c
#define IsValidArchiveHeader target_0202da58
#define strcmp target_020ab570
#define DynamicCast target_020b6384
#define DaysBetweenTransferDates target_021de5a8
#define GetCurrentTransferEntryName target_021ee154
#define ReplaceTransferPromptCallback target_021fc664
#define ClearTransferPromptIfIdle target_021fc6c4
#define RouteTransferPrompt target_02200620
#define NormalizeTransferMode target_0220247c
#define GetTransferRecordPayloadBuffer target_02202954
#define FindTransferRecordSlot target_02202ae0
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define GetTransferRecordInPair target_021ed528
#define SelectTransferDialogSprites target_021fc8ec
#define GetTransferBuffer_0220298c target_0220298c
#define CopyTilesWithDefault target_01ff87cc
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMessageArg target_0200c250
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define CommitSaveWithWorkerSync target_0202c25c
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptWindow_02038514 target_02038514
#define ConfigurePromptWindow_020386ec target_020386ec
#define ClampKeyboardValues target_0203d36c
#define MemCopyAsm target_020956d8
#define RTC_ConvertSecondToDateTime target_0209d000
#define snprintf target_020ab05c
#define MemClear target_020b68d0
#define ParseTransferDate target_021de888
#define ParseTransferRecordNumber target_021dea28
#define FormatTransferNumber target_021debec
#define RestoreTransferState target_021e6ec4
#define UpdateTransferSlotActions target_021ed7dc
#define FocusTransferRecordEntry target_021ede64
#define BeginTransferPromptTransition target_021ee264
#define ParseDateAndCheckTransferRecord target_021efae8
#define GetTransferTimeRemaining target_021efc98
#define ReadTransferDateField target_021efdc0
#define InitFourSlotsInvalid target_021efe84
#define ProcessTransferStateTable target_021efea0
#define ValidateTransferRecordBuffers target_021f007c
#define RefreshTransferRecordList target_021f43c0
#define ConfigureTransferSelectionBindings target_021f9d50
#define ShowTransferSelectionPreview target_021fae40
#define SetTransferPromptCallback target_021fc004
#define StartAlternateTransferPromptAction target_021fc350
#define SetTransferDialogText target_021fc71c
#define ShowTransferMenuPrompt target_021fcb2c
#define GetTransferRecordDateAndApply target_02201554
#define GetTransferRecordDateAndApplyAlt target_02201664
#define SetTransferSlotEnabled target_0220185c
#define DrawSceneText_02201974 target_02201974
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSelectionPreview target_02201e48
#define OpenTransferRecordEntryPreview target_022021d4
#define RequestTransferPreviewRefresh target_022022b0
#define UpdateTransferEntrySprites target_022026c4
#define ResetTransferRecordStatistics target_02202a14
#define SetTransferRecordCount target_02202ec4
#define UpdateTransferNumberWidgets target_02202f1c
#define StartTransferPayloadLoad target_022034c8
#define StartTransferPayloadLoadAlt target_02203508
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
extern M2C_UNK * GetTransferContext_020263b8();
extern M2C_UNK * GetTransferMessageBuffer();
extern s32 ForwardConnectionCommand();
extern s32 ValidateRecordChecksum();
extern s32 IsValidArchiveHeader();
extern s32 strcmp();
extern s32 DynamicCast();
extern s32 DaysBetweenTransferDates();
extern s32 GetCurrentTransferEntryName();
extern s32 ReplaceTransferPromptCallback();
extern s32 ClearTransferPromptIfIdle();
extern s32 RouteTransferPrompt();
extern s32 NormalizeTransferMode();
extern s32 GetTransferRecordPayloadBuffer();
extern s32 FindTransferRecordSlot();
extern s8 * ExpandTextMarkers();
extern s8 * GetMessageString();
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_021a2760[];
extern u8 target_021a2b80[];
extern u8 target_021a2b84[];
extern u8 target_021a2b90[];
extern u8 target_021a2bb8[];
extern u8 target_021a2bc8[];
extern u8 target_021a2bd0[];
extern u8 target_021a2bd8[];
extern u8 target_021a2d24[];
extern u8 target_021a4d24[];
extern u8 target_021cad24[];
extern u8 target_02203b20[];
extern u8 target_02203b28[];
extern u8 target_02203b38[];
extern u8 target_02203b5c[];
extern u8 target_02204fa0[];
extern u8 target_022051b0[];
extern u8 target_022052c8[];
extern u8 target_02205fa0[];
extern u8 target_022082b0[];
extern void * GetTransferRecordInPair();
extern void * SelectTransferDialogSprites();
extern void * GetTransferBuffer_0220298c();
extern void CopyTilesWithDefault();
extern void PlaySoundEffect();
extern void SetSpriteAnimationIndex();
extern void SetMessageArg();
extern void SetControlVisibility();
extern void SetEntryAnimation();
extern void CommitSaveWithWorkerSync();
extern void ActivateButtonAndPlaySound();
extern void ConfigurePromptActions_02038290();
extern void ConfigurePromptWindow_02038514();
extern void ConfigurePromptWindow_020386ec();
extern void ClampKeyboardValues();
extern void MemCopyAsm();
extern void RTC_ConvertSecondToDateTime();
extern void snprintf();
extern void MemClear();
extern void ParseTransferDate();
extern void ParseTransferRecordNumber();
extern void FormatTransferNumber();
extern void RestoreTransferState();
extern void UpdateTransferSlotActions();
extern void target_021eda80();
extern void FocusTransferRecordEntry();
extern void BeginTransferPromptTransition();
extern void ParseDateAndCheckTransferRecord();
extern void GetTransferTimeRemaining();
extern void ReadTransferDateField();
extern void InitFourSlotsInvalid();
extern void ProcessTransferStateTable();
extern void ValidateTransferRecordBuffers();
extern void RefreshTransferRecordList();
extern void ConfigureTransferSelectionBindings();
extern void ShowTransferSelectionPreview();
extern void SetTransferPromptCallback();
extern void StartAlternateTransferPromptAction();
extern void SetTransferDialogText();
extern void ShowTransferMenuPrompt();
extern void GetTransferRecordDateAndApply();
extern void GetTransferRecordDateAndApplyAlt();
extern void SetTransferSlotEnabled();
extern void DrawSceneText_02201974();
extern void SetTransferPromptEnabled();
extern void SetTransferSelectionPreview();
extern void OpenTransferRecordEntryPreview();
extern void RequestTransferPreviewRefresh();
extern void UpdateTransferEntrySprites();
extern void ResetTransferRecordStatistics();
extern void SetTransferRecordCount();
extern void UpdateTransferNumberWidgets();
extern void StartTransferPayloadLoad();
extern void StartTransferPayloadLoadAlt();

void DecodeClampedDate(undefined *arg0, undefined *arg1, undefined *arg2, undefined *arg3, byte * slot_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;

  
  uVar1 = (uint)*slot_4;
  uVar2 = (uint)slot_4[1];
  uVar3 = (uint)slot_4[2];
  if (99 < uVar1) {
    uVar1 = 99;
  }
  if (0xc < uVar2) {
    uVar2 = 0xc;
  }
  if (0x1f < uVar3) {
    uVar3 = 0x1f;
  }
  if (uVar2 < 1U) {
    uVar2 = 1;
  }
  if (uVar3 < 1U) {
    uVar3 = 1;
  }
  if (arg1 != (undefined *)0x0) {
    *(uint *)arg1 = uVar1 + 2000;
  }
  if (arg2 != (undefined *)0x0) {
    *(uint *)arg2 = uVar2;
  }
  if (arg3 != (undefined *)0x0) {
    *(uint *)arg3 = uVar3;
  }
  return;
}
