/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferForwardRecordPairCommand ov005_021ef388_usa_pair_copy
#define GetTransferContext_020263b8 target_020263b8
#define ForwardConnectionCommand target_02026894
#define GetTransferRecordInPair target_021ed528
#define UpdateTransferRecordValue target_021ef72c
#define GetMessageString target_0200c3cc
#define Call_QueueWorkerCommand1 target_02026814
#define Call_QueueWorkerCommand2 target_0202682c
#define Call_QueueWorkerCommand8 target_0202686c
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define ConfigurePromptWindow_020386ec target_020386ec
#define DaysBetweenTransferDates target_021de5a8
#define LoadTransferScreenAssets target_021ef884
#define GetTransferTimeRemaining target_021efc98
#define ValidateTransferRecordBuffers target_021f007c
#define GetActiveTransferEntry target_021f0910
#define SetTransferBrowserControlsVisibility target_021f46a4
#define ConfigureTransferSelectionBindings target_021f9d50
#define ShowTransferSelectionPreview target_021fae40
#define SetTransferPanelCallback target_021fbcd8
#define StartAlternateTransferPromptAction target_021fc350
#define SetTransferDialogText target_021fc71c
#define SelectTransferDialogSprites target_021fc8ec
#define ShowTransferMenuPrompt target_021fcb2c
#define DisableAllTransferSlots target_0220193c
#define SetTransferPromptEnabled target_02201bec
#define StartTransferPromptAnimation target_02202800
#define GetTransferBuffer_0220298c target_0220298c
#define GetTransferPromptPayloadBuffer target_022029dc
#define LoadTransferRecordData target_02202a90
#define UpdateTransferNumberWidgets target_02202f1c
#define ResetTransferStreamState target_0220348c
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02203928;
extern M2C_UNK target_02203b44;
extern M2C_UNK target_02203b50;
extern M2C_UNK target_02203b5c;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205840;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_02206280;
extern s32 GetMessageString();
extern s32 GetTransferContext_020263b8();
extern s32 Call_QueueWorkerCommand1();
extern s32 Call_QueueWorkerCommand2();
extern s32 Call_QueueWorkerCommand8();
extern s32 ForwardConnectionCommand();
extern s32 ComputeRecordChecksum();
extern s32 ComputeSaveRecordChecksum();
extern s32 ConfigurePromptWindow_020386ec();
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s32 DaysBetweenTransferDates();
extern s32 GetTransferRecordInPair();
extern s32 UpdateTransferRecordValue();
extern s32 LoadTransferScreenAssets();
extern s32 GetTransferTimeRemaining();
extern s32 ValidateTransferRecordBuffers();
extern s32 GetActiveTransferEntry();
extern s32 SetTransferBrowserControlsVisibility();
extern s32 ConfigureTransferSelectionBindings();
extern s32 ShowTransferSelectionPreview();
extern s32 SetTransferPanelCallback();
extern s32 StartAlternateTransferPromptAction();
extern s32 SetTransferDialogText();
extern s32 SelectTransferDialogSprites();
extern s32 ShowTransferMenuPrompt();
extern s32 DisableAllTransferSlots();
extern s32 SetTransferPromptEnabled();
extern s32 StartTransferPromptAnimation();
extern s32 GetTransferBuffer_0220298c();
extern s32 GetTransferPromptPayloadBuffer();
extern s32 LoadTransferRecordData();
extern s32 UpdateTransferNumberWidgets();
extern s32 ResetTransferStreamState();
extern u8 target_02203b20;
extern u8 target_02203b28;
extern void *target_021a2b90;

void TransferForwardRecordPairCommand(void *arg0) {
    s32 *temp_r5;
    s8 *temp_r0;

    temp_r5 = GetTransferContext_020263b8();
    temp_r0 = GetTransferRecordInPair((s32) arg0, target_021a2b80, target_021a2bd0);
    *temp_r0 = 1;
    ForwardConnectionCommand((s32) temp_r5, (s32) &target_02203b5c, (s32) (temp_r0 + 4), 1, &target_02203928, 1, UpdateTransferRecordValue, arg0);
    { typedef struct { u32 x; u32 y; } Pair; *(Pair *)&(M2C_FIELD(arg0, s32 *, 0x2588)) = *(const Pair *)&(M2C_FIELD(&target_02205fa0, s32 *, 0x330)); }
}
