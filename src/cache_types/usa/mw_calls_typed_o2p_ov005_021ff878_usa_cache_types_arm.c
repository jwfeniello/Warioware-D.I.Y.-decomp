/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferProfileName ov005_021ff878_usa_cache_types
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
#define RegisterChannelItem target_020199fc
#define RegisterPendingChannelItem target_02019c64
#define GetTransferChannelChecked target_0201d91c
#define HasTransferField0C target_0201daf4
#define IsChannelIdle target_0201dc28
#define HasTransferChannelResult target_0201dc60
#define GetTransferChannelMode target_0201dc78
#define GetChannelPeerInfo target_0201dfa8
#define CopyChannelPeerRecord target_0201dffc
#define SelectMatchingChannelPeer target_0201e050
#define GetChannelCurrentState target_0201e16c
#define AllocateSceneMemory target_02027ae0
#define FreeSceneMemory target_02027b5c
#define ClearSaveRecordIfEnabled target_0202878c
#define IsValidArchiveHeader target_0202da58
#define IsEntryFlagSet target_020400d8
#define IsTransferReceiveModeActive target_021ea9f4
#define IsTransferSendModeActive target_021fa288
#define HandleTransferPromptChoiceState target_021fe940
#define CheckTransferChoiceResult target_021fea1c
#define GetTransferModeIndex target_021ff568
#define IsTransferChannelIdle target_021ff5a0
#define GetTransferChannelStatus target_021ff998
#define SetTransferChannelByte target_0220137c
#define NormalizeTransferMode target_0220247c
#define IsTransferIdleFlagClear target_0220286c
#define IsTransferWidgetActive target_02202b54
#define IsTransferWidgetInactive target_02202b90
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define GetActiveChannelMask_0201e1ac target_0201e1ac
#define CountActiveChannels target_0201e204
#define GetTransferStateByte target_0201dc54
#define RequestChannelClose_0201de8c target_0201de8c
#define ReadTransferSelectionAndReply target_021e5a34
#define GetChannelBuffer target_0201eb90
#define CopyTilesWithDefault target_01ff87cc
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMessageArg target_0200c250
#define SetControlVisibility target_0200ea20
#define ResetChannelRequest target_020186dc
#define AssertChannelStateMatches target_02018744
#define SetChannelRequestParams target_0201896c
#define SetChannelItemParams target_02018c48
#define InitDefaultChannelConfig target_0201d7d0
#define SelectChannelTransferSize target_0201d820
#define StoreWordPairAt4 target_0201d94c
#define AllocChannelBuffers target_0201d954
#define DrainChannelAndReset target_0201db08
#define RequestChannelTransitionIfIdle target_0201dba4
#define RequestChannelClose_0201dd94 target_0201dd94
#define SetTransferChoiceFlags target_0201de60
#define RequestChannelTransition target_0201def8
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptWindow_02038514 target_02038514
#define ConfigurePromptWindow_02038600 target_02038600
#define ConfigurePromptWindow_020386ec target_020386ec
#define HideTransferPromptControls target_020387d4
#define DrawMenuEntryBarChart target_02041490
#define LayoutMenuPanelByMode target_02041bbc
#define StartWidgetFadeOutAnimation target_02042694
#define SetField2AC target_02042c20
#define MemClear target_020b68d0
#define SetSpritePosition_021e3ba4 target_021e3ba4
#define RegisterTransferChannelItem target_021e9e20
#define ShowTransferErrorIndicator target_021fb020
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferPromptCallback target_021fc004
#define StartTransferPromptAction target_021fc26c
#define SetTransferDialogText target_021fc71c
#define ShowTransferMenuPrompt target_021fcb2c
#define ToggleTransferPanelLayout target_021fd248
#define ReleaseTransferLists target_021fd420
#define ShowTransferChoiceWidgets_021fd478 target_021fd478
#define ResetTransferWidgets4At94AC target_021fdb18
#define ResetTransferWidgets10AtE3FC target_021fecd8
#define InitializeTransferChannel target_021ff3b8
#define CloseTransferDialog target_021ff514
#define RequestTransferChannelItem target_021ff748
#define UpdateTransferChannelInfo target_021ff8f0
#define ResetTransferPromptState target_021ff934
#define InitializeTransferPromptLists target_021ffbb4
#define DispatchTransferPromptCallback target_021ffc0c
#define ShowTransferErrorDialog target_021ffddc
#define ResetTransferPromptFields target_021fff00
#define ConfigureTransferPrompt target_021fff34
#define SetTransferSlotEnabled target_0220185c
#define DrawSceneText_02201974 target_02201974
#define UpdateTransferChoiceWidgets target_02201a5c
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSelectionControlVisibility target_02201cac
#define SetTransferSelectionPreview target_02201e48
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
extern s32 RegisterChannelItem();
extern s32 RegisterPendingChannelItem();
extern s32 GetTransferChannelChecked();
extern s32 HasTransferField0C();
extern s32 IsChannelIdle();
extern s32 HasTransferChannelResult();
extern s32 GetTransferChannelMode();
extern s32 GetChannelPeerInfo();
extern s32 CopyChannelPeerRecord();
extern s32 SelectMatchingChannelPeer();
extern s32 GetChannelCurrentState();
extern s32 AllocateSceneMemory();
extern s32 FreeSceneMemory();
extern s32 ClearSaveRecordIfEnabled();
extern s32 IsValidArchiveHeader();
extern s32 IsEntryFlagSet();
extern s32 IsTransferReceiveModeActive();
extern s32 IsTransferSendModeActive();
extern s32 HandleTransferPromptChoiceState();
extern s32 CheckTransferChoiceResult();
extern s32 GetTransferModeIndex();
extern s32 IsTransferChannelIdle();
extern s32 GetTransferChannelStatus();
extern s32 SetTransferChannelByte();
extern s32 NormalizeTransferMode();
extern s32 IsTransferIdleFlagClear();
extern s32 IsTransferWidgetActive();
extern s32 IsTransferWidgetInactive();
extern s8 * ExpandTextMarkers();
extern s8 * GetMessageString();
extern u32 GetActiveChannelMask_0201e1ac();
extern u32 CountActiveChannels();
extern u8 GetTransferStateByte();
extern u8 RequestChannelClose_0201de8c();
extern u8 target_021a2760[];
extern u8 target_021a2b34[];
extern u8 target_021a2b84[];
extern u8 target_021a2bc8[];
extern u8 target_021a2d5f[];
extern u8 target_021a5d24[];
extern u8 ReadTransferSelectionAndReply();
extern u8 target_02204fa0[];
extern u8 target_022055f8[];
extern u8 target_02205640[];
extern u8 target_02205fa0[];
extern u8 target_02206060[];
extern void * GetChannelBuffer();
extern void CopyTilesWithDefault();
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void SetSpriteAnimationIndex();
extern void SetMessageArg();
extern void SetControlVisibility();
extern void ResetChannelRequest();
extern void AssertChannelStateMatches();
extern void SetChannelRequestParams();
extern void SetChannelItemParams();
extern void InitDefaultChannelConfig();
extern void SelectChannelTransferSize();
extern void StoreWordPairAt4();
extern void AllocChannelBuffers();
extern void DrainChannelAndReset();
extern void RequestChannelTransitionIfIdle();
extern void RequestChannelClose_0201dd94();
extern void SetTransferChoiceFlags();
extern void RequestChannelTransition();
extern void ActivateButtonAndPlaySound();
extern void ConfigurePromptActions_02038290();
extern void ConfigurePromptWindow_02038514();
extern void ConfigurePromptWindow_02038600();
extern void ConfigurePromptWindow_020386ec();
extern void HideTransferPromptControls();
extern void DrawMenuEntryBarChart();
extern void LayoutMenuPanelByMode();
extern void StartWidgetFadeOutAnimation();
extern void SetField2AC();
extern void MemClear();
extern void SetSpritePosition_021e3ba4();
extern void RegisterTransferChannelItem();
extern void ShowTransferErrorIndicator();
extern void DrawTransferModeTilemap();
extern void SetTransferPromptCallback();
extern void StartTransferPromptAction();
extern void SetTransferDialogText();
extern void ShowTransferMenuPrompt();
extern void ToggleTransferPanelLayout();
extern void ReleaseTransferLists();
extern void ShowTransferChoiceWidgets_021fd478();
extern void ResetTransferWidgets4At94AC();
extern void ResetTransferWidgets10AtE3FC();
extern void target_021fee74();
extern void InitializeTransferChannel();
extern void CloseTransferDialog();
extern void QueueTransferChannelRequest();
extern void QueueTransferChannelItem();
extern void RequestTransferChannelItem();
extern void target_021ff878();
extern void UpdateTransferChannelInfo();
extern void ResetTransferPromptState();
extern void InitializeTransferPromptLists();
extern void DispatchTransferPromptCallback();
extern void ShowTransferErrorDialog();
extern void ResetTransferPromptFields();
extern void ConfigureTransferPrompt();
extern void SetTransferSlotEnabled();
extern void DrawSceneText_02201974();
extern void UpdateTransferChoiceWidgets();
extern void RefreshTransferPanelEntrySprites();
extern void SetTransferPromptEnabled();
extern void SetTransferSelectionControlVisibility();
extern void SetTransferSelectionPreview();
extern void SetTransferWidgetAnimations();

void QueueTransferProfileName(undefined *arg0)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = *(int *)(arg0 + 0x39fac);
  uVar1 = 0;
  do {
    *(undefined1 *)(iVar2 + uVar1) = *(undefined1 *)(uVar1 + ((u32)target_021a2d5f));
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x13);
  *(undefined1 *)(*(int *)(arg0 + 0x39fac) + 0x12) = (*(unsigned char *)(target_02204fa0+0x2));
  QueueTransferChannelRequest(arg0,0,*(undefined **)(arg0 + 0x39fac),0x20);
  QueueTransferChannelItem(arg0,0,*(int *)(arg0 + 0x39fb0),0x20);
  return;
}
