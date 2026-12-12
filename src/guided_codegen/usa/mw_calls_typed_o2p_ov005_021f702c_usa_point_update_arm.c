/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferScrollButtonHandlerPrev ov005_021f702c_usa_point_update
#define SelectTransferScrollTarget target_021f37a0
#define ResetAnimationIfActive target_0200e460
#define Transfer_GetByte31F8 target_02026428
#define LookUpSaveRecordSlot target_0202669c
#define SetTransferRequest16C target_020267b0
#define CommitSaveWithWorkerSync target_0202c25c
#define sprintf target_020ab084
#define strcmp target_020ab570
#define CompareDates target_021de788
#define IsTransferReceiveModeActive target_021ea9f4
#define GetTransferColumn09F4 target_021f09f4
#define GetTransferColumn0B54 target_021f0b54
#define GetTransferColumn0BBC target_021f0bbc
#define GetTransferBankColumn0CF0 target_021f0cf0
#define GetTransferBankColumn0D38 target_021f0d38
#define IsTransferRecordScrolling target_021f2d08
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define ShowTransferMenuPrompt target_021fcb2c
#define HandleTransferPromptChoiceState target_021fe940
#define CloseTransferDialog target_021ff514
#define DisableAllTransferSlots target_0220193c
#define NormalizeTransferMode target_0220247c
#define StartTransferPayloadLoad target_022034c8
#define StartTransferPayloadLoadAlt target_02203508
#define GetTouchPosition target_020059b4
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define GetTransferContext_020263b8 target_020263b8
#define GetTransferColumnEntryPtr target_021f09b0
#define ClearTransferPromptIfIdle target_021fc6c4
#define ResetTransferPromptFields target_021fff00
#define RouteTransferPrompt target_02200620
#define GetTransferBuffer_02202904 target_02202904
#define _s32_div_f target_020b3f68
#define GetMessageString target_0200c3cc
#define strcpy target_020ab428
#define strcat target_020ab540
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define Transfer_Call02021f44 target_02026634
#define Transfer_Call02022044 target_02026664
#define Transfer_Call0202220c target_020266c4
#define Transfer_Call02022258 target_020266d4
#define Transfer_Call02026748 target_02026738
#define LoadTransferRecordArchive target_0202b44c
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptWindow_02038514 target_02038514
#define ConfigurePromptWindow_020386ec target_020386ec
#define WriteEditedText_0203b55c target_0203b55c
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define MemClear target_020b68d0
#define ParseTransferDate target_021de888
#define SetScrollValueTop target_021e3bb0
#define SetScrollValueBottom_021e3bd0 target_021e3bd0
#define DecodeClampedDate target_021eff84
#define UpdateTransferSessionCheckState target_021effe0
#define ProcessTransferEntry target_021f0d7c
#define ClampInt_021f384c target_021f384c
#define RefreshTransferRecordList target_021f43c0
#define PositionTransferScrollRows target_021f6f20
#define SaveTransferChanges target_021f8284
#define RefreshTransferSlotActions target_021f8304
#define DrawTransferEntryStatusText target_021f84b0
#define SetTransferMenuAction target_021f8598
#define IncrementTransferCounter target_021f8634
#define UpdateTransferEntryScrollAnimation target_021f8c80
#define ConfigureTransferSelectionBindings target_021f9d50
#define ResetTransferSelectionPreview_StoredMode target_021f9f98
#define StartTransferPromptWithSound target_021fb6cc
#define HideTransferPromptAndRestart target_021fbd50
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
#define CommitTransferAndSave target_02200088
#define SetTransferSlotEnabled target_0220185c
#define UpdateTransferChoiceWidgets target_02201a5c
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferPromptEnabled target_02201bec
#define ConfigureTransferTransition target_0220276c
#define StartTransferPromptAnimation target_02202800
#define ResetTransferRecordStatistics target_02202a14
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
extern s32 ResetAnimationIfActive();
extern s32 Transfer_GetByte31F8();
extern s32 LookUpSaveRecordSlot();
extern s32 SetTransferRequest16C();
extern s32 CommitSaveWithWorkerSync();
extern s32 sprintf();
extern s32 strcmp();
extern s32 CompareDates();
extern s32 IsTransferReceiveModeActive();
extern s32 GetTransferColumn09F4();
extern s32 GetTransferColumn0B54();
extern s32 GetTransferColumn0BBC();
extern s32 GetTransferBankColumn0CF0();
extern s32 GetTransferBankColumn0D38();
extern s32 IsTransferRecordScrolling();
extern s32 MarkTransferPromptRequestAndCheckIdle();
extern s32 ShowTransferMenuPrompt();
extern s32 HandleTransferPromptChoiceState();
extern s32 CloseTransferDialog();
extern s32 DisableAllTransferSlots();
extern s32 NormalizeTransferMode();
extern s32 StartTransferPayloadLoad();
extern s32 StartTransferPayloadLoadAlt();
extern u16 * GetTouchPosition();
extern u32 ExpandTextMarkers();
extern u32 SetMessageArg();
extern u32 GetTransferContext_020263b8();
extern u32 GetTransferColumnEntryPtr();
extern u32 target_021f0b10();
extern u32 SelectTransferScrollTarget();
extern u32 ClearTransferPromptIfIdle();
extern u32 ResetTransferPromptFields();
extern u32 RouteTransferPrompt();
extern u32 GetTransferBuffer_02202904();
extern u64 _s32_div_f();
extern u8 * GetMessageString();
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_021a2760[];
extern u8 target_021a2b5f[];
extern u8 target_021a2b65[];
extern u8 target_021a2b80[];
extern u8 target_021a2b84[];
extern u8 target_021a2b90[];
extern u8 target_021a2bc8[];
extern u8 target_021a2d24[];
extern u8 target_021a4d24[];
extern u8 target_021a59f8[];
extern u8 target_021cad24[];
extern u8 target_02203ae4[];
extern u8 target_02203ae8[];
extern u8 target_02203af0[];
extern u8 target_02203af4[];
extern u8 target_02203af8[];
extern u8 target_02204fa0[];
extern u8 target_02204fa8[];
extern u8 target_022053a0[];
extern u8 target_022053d8[];
extern u8 target_022053e0[];
extern u8 target_022053e8[];
extern u8 target_02205468[];
extern u8 target_02205520[];
extern u8 target_02205fa0[];
extern u8 target_02206028[];
extern u8 target_02206408[];
extern u8 target_022082b0[];
extern u8 target_022084c8[];
extern u8 target_022084d0[];
extern void * strcpy();
extern void * strcat();
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void SetSpriteAnimationIndex();
extern void SetEntryAnimation();
extern void Transfer_Call02021f44();
extern void Transfer_Call02022044();
extern void Transfer_Call0202220c();
extern void Transfer_Call02022258();
extern void Transfer_Call02026748();
extern void LoadTransferRecordArchive();
extern void ConfigurePromptActions_02038290();
extern void ConfigurePromptWindow_02038514();
extern void ConfigurePromptWindow_020386ec();
extern void WriteEditedText_0203b55c();
extern void MemFill32_0209561c();
extern void MemCopyAsm();
extern void MemClear();
extern void ParseTransferDate();
extern void SetScrollValueTop();
extern void SetScrollValueBottom_021e3bd0();
extern void DecodeClampedDate();
extern void UpdateTransferSessionCheckState();
extern void ProcessTransferEntry();
extern void ClampInt_021f384c();
extern void RefreshTransferRecordList();
extern void PositionTransferScrollRows();
extern void SaveTransferChanges();
extern void RefreshTransferSlotActions();
extern void DrawTransferEntryStatusText();
extern void SetTransferMenuAction();
extern void IncrementTransferCounter();
extern void UpdateTransferEntryScrollAnimation();
extern void ConfigureTransferSelectionBindings();
extern void ResetTransferSelectionPreview_StoredMode();
extern void StartTransferPromptWithSound();
extern void HideTransferPromptAndRestart();
extern void SetTransferPromptCallback();
extern void SetTransferDialogText();
extern void QueueTransferChannelRequest();
extern void QueueTransferChannelItem();
extern void CommitTransferAndSave();
extern void SetTransferSlotEnabled();
extern void UpdateTransferChoiceWidgets();
extern void RefreshTransferPanelEntrySprites();
extern void SetTransferPromptEnabled();
extern void ConfigureTransferTransition();
extern void StartTransferPromptAnimation();
extern void ResetTransferRecordStatistics();

void TransferScrollButtonHandlerPrev(void *param_1, int param_2, u32 slot_2, undefined4 slot_3)

{

  int iVar1;
  
  SelectTransferScrollTarget(param_1,(void *)param_2,*(int *)((*(s32 *)target_021a2b90) + 0xf68) + -1,slot_3);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02204fa0+0x538));
      point.y = ((*(s32 *)(target_02204fa0+0x53c)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(param_2 + 0x74)) = point;
  }
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02204fa0+0x530));
      point.y = ((*(s32 *)(target_02204fa0+0x534)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(param_2 + 0x7c)) = point;
  }
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02204fa0+0x528));
      point.y = ((*(s32 *)(target_02204fa0+0x52c)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(param_2 + 0x5c)) = point;
  }
  *(undefined4 *)((*(s32 *)target_021a2b90) + 0xf80) = 8;
  return;
}
