/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestTransferChannelItem ov005_021ff748_usa_variable_lifetimes
#define AssertChannelStateMatches target_02018744
#define RegisterChannelItem target_020199fc
#define GetTransferChannelChecked target_0201d91c
#define GetActiveChannelMask_0201e1ac target_0201e1ac
#define SetChannelRequestParams target_0201896c
#define ReleaseTransferChannelItem target_021e6cbc
#define GetTransferContext_020263b8 target_020263b8
#define RegisterPendingChannelItem target_02019c64
#define HasTransferField0C target_0201daf4
#define IsChannelIdle target_0201dc28
#define IsTransferStateAReady target_020264ac
#define IsTransferStateBReady target_020264d8
#define Transfer_GetWord31B0 target_02026504
#define Transfer_GetByte31F7 target_020267f0
#define SetTransferFlag317E target_02026800
#define MatchTransferRecordFormat target_021deaa8
#define IsTransferReceiveModeActive target_021ea9f4
#define GetTransferRecordSlotAtOffset target_021f5b68
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define ClearTransferPromptIfIdle target_021fc6c4
#define HandleTransferPromptChoiceState target_021fe940
#define GetTransferChannelStatus target_021ff998
#define IsTransferStatus3Or5 target_02200328
#define UpdateTransferPromptChoice target_022004ac
#define NormalizeTransferMode target_0220247c
#define IsTransferIdleFlagClear target_0220286c
#define IsTransferWidgetActive target_02202b54
#define IsTransferWidgetInactive target_02202b90
#define GetMessageString target_0200c3cc
#define GetTransferStateByte target_0201dc54
#define Transfer_GetByte31E7 target_02026714
#define ReadTransferSelectionAndReply target_021e5a34
#define SeekControlAnimationToEnd target_0200e360
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define ResetChannelRequest target_020186dc
#define SetChannelItemParams target_02018c48
#define DrainChannelAndReset target_0201db08
#define Transfer_Call0202178c target_02026418
#define Transfer_Call02021ae8 target_02026584
#define SetTransferFlag314B target_02026724
#define OpenRecordEntry target_0202bff0
#define ConfigurePromptWindow_020386ec target_020386ec
#define HideTransferPromptControls target_020387d4
#define LayoutKeyboardTextControls target_020422a8
#define StartWidgetFadeInAnimation target_02042710
#define SetTransferPromptCallback target_021fc004
#define ShowTransferMenuPrompt target_021fcb2c
#define ResetTransferWidgets10AtE3FC target_021fecd8
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
#define InitializeTransferPromptLists target_021ffbb4
#define DispatchTransferPromptCallback target_021ffc0c
#define ShowTransferErrorDialog target_021ffddc
#define ResetTransferPromptFields target_021fff00
#define ShowMenuStatusDetails target_02200164
#define OpenMenuActionDialog target_02200344
#define ClearTransferContextFlags target_022003f0
#define UpdateTransferChoiceWidgets target_02201a5c
#define SetTransferSelectionPreview target_02201e48
#define RequestTransferPreviewRefresh target_022022b0
#define UpdateTransferEntrySprites target_022026c4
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
extern int RegisterChannelItem();
extern int RegisterPendingChannelItem();
extern int GetTransferChannelChecked();
extern int HasTransferField0C();
extern int IsChannelIdle();
extern int IsTransferStateAReady();
extern int IsTransferStateBReady();
extern int Transfer_GetWord31B0();
extern int Transfer_GetByte31F7();
extern int SetTransferFlag317E();
extern int MatchTransferRecordFormat();
extern int IsTransferReceiveModeActive();
extern int GetTransferRecordSlotAtOffset();
extern int MarkTransferPromptRequestAndCheckIdle();
extern int ClearTransferPromptIfIdle();
extern int HandleTransferPromptChoiceState();
extern int GetTransferChannelStatus();
extern int IsTransferStatus3Or5();
extern int UpdateTransferPromptChoice();
extern int NormalizeTransferMode();
extern int IsTransferIdleFlagClear();
extern int IsTransferWidgetActive();
extern int IsTransferWidgetInactive();
extern signed char * GetMessageString();
extern u8 target_0219f010[];
extern u8 target_021a2760[];
extern u8 target_021a2b34[];
extern u8 target_021a2b80[];
extern u8 target_021a2b84[];
extern u8 target_021a2b90[];
extern u8 target_021a2bc8[];
extern u8 target_021a2bd0[];
extern u8 target_021a2d24[];
extern u8 target_021a5d24[];
extern u8 target_02204fa0[];
extern u8 target_02205fa0[];
extern unsigned char GetTransferStateByte();
extern unsigned char Transfer_GetByte31E7();
extern unsigned char ReadTransferSelectionAndReply();
extern unsigned int SeekControlAnimationToEnd();
extern unsigned int GetActiveChannelMask_0201e1ac();
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void SetEntryAnimation();
extern void ShowControlWithParams();
extern void ResetChannelRequest();
extern void AssertChannelStateMatches();
extern void SetChannelRequestParams();
extern void SetChannelItemParams();
extern void DrainChannelAndReset();
extern void Transfer_Call0202178c();
extern void Transfer_Call02021ae8();
extern void SetTransferFlag314B();
extern void OpenRecordEntry();
extern void ConfigurePromptWindow_020386ec();
extern void HideTransferPromptControls();
extern void LayoutKeyboardTextControls();
extern void StartWidgetFadeInAnimation();
extern void ReleaseTransferChannelItem();
extern void SetTransferPromptCallback();
extern void ShowTransferMenuPrompt();
extern void ResetTransferWidgets10AtE3FC();
extern void target_021fee74();
extern void QueueTransferChannelRequest();
extern void QueueTransferChannelItem();
extern void InitializeTransferPromptLists();
extern void DispatchTransferPromptCallback();
extern void ShowTransferErrorDialog();
extern void ResetTransferPromptFields();
extern void ShowMenuStatusDetails();
extern void OpenMenuActionDialog();
extern void ClearTransferContextFlags();
extern void UpdateTransferChoiceWidgets();
extern void SetTransferSelectionPreview();
extern void RequestTransferPreviewRefresh();
extern void UpdateTransferEntrySprites();

void  RequestTransferChannelItem(void *a1, char a2)
{
  int v7; 
  int v4; 
  int v6; 
  void *v3; 
  void *v8; 
  int v9; 
  unsigned int v10; 

  v3 = (void *)(*(u32 *)target_021a2b34);
  v4 = *((u32 *)a1 + 41887);
  v6 = GetTransferChannelChecked((void *)(*(u32 *)target_021a2b34));
  v7 = *(u32 *)(v4 + 156);
  v8 = (void *)v6;
  if ( v7 == 1 )
  {
    v9 = 0;
  }
  else if ( v7 == 2 )
  {
    v9 = 0;
  }
  else
  {
    ReleaseTransferChannelItem((void *)v4);
    AssertChannelStateMatches((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 192) = 12;
    AssertChannelStateMatches((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 196) = 0;
    AssertChannelStateMatches((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 200) = 1;
    v10 = GetActiveChannelMask_0201e1ac(v3, 0);
    AssertChannelStateMatches((void *)(v4 + 152), 0);
    *(u32 *)(v4 + 204) = v10;
    *(u8 *)(v4 + 292) = a2;
    SetChannelRequestParams((void *)(v4 + 152), (void *)(v4 + 292), 1);
    RegisterChannelItem(v8, (void *)(v4 + 152));
    v9 = 1;
  }
  if ( v9 == 0 )
    *((u8 *)a1 + 167564) = 1;
}
