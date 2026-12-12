/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferSessionCheckState ov005_021effe0_usa_compiler_settings
#define RefreshTransferRecordList target_021f43c0
#define GetTransferContext_020263b8 target_020263b8
#define Call_QueueWorkerCommand1 target_02026814
#define Call_QueueWorkerCommand2 target_0202682c
#define Call_QueueWorkerCommand8 target_0202686c
#define strcmp target_020ab570
#define DaysBetweenTransferDates target_021de5a8
#define GetTransferPromptPayloadBuffer target_022029dc
#define FindTransferRecordSlot target_02202ae0
#define GetMessageString target_0200c3cc
#define GetTransferRecordInPair target_021ed528
#define GetActiveTransferEntry target_021f0910
#define SelectTransferDialogSprites target_021fc8ec
#define GetTransferBuffer_0220298c target_0220298c
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define ConfigurePromptWindow_020386ec target_020386ec
#define MemClear target_020b68d0
#define LoadTransferScreenAssets target_021ef884
#define GetTransferTimeRemaining target_021efc98
#define ReadTransferDateField target_021efdc0
#define ValidateTransferRecordBuffers target_021f007c
#define SetTransferBrowserControlsVisibility target_021f46a4
#define ConfigureTransferSelectionBindings target_021f9d50
#define ShowTransferSelectionPreview target_021fae40
#define SetTransferPanelCallback target_021fbcd8
#define StartAlternateTransferPromptAction target_021fc350
#define SetTransferDialogText target_021fc71c
#define ShowTransferMenuPrompt target_021fcb2c
#define DisableAllTransferSlots target_0220193c
#define SetTransferPromptEnabled target_02201bec
#define StartTransferPromptAnimation target_02202800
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
M2C_UNK * GetTransferContext_020263b8();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02203b44;
extern M2C_UNK target_02203b50;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205840;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_02206278;
extern M2C_UNK target_02206280;
extern M2C_UNK target_02206330;
extern M2C_UNK target_02206340;
extern s32 target_021a2760;
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s32 target_02203b5c;
extern u8 target_02203b20;
extern u8 target_02203b28;
extern u8 target_02203b38;
extern void *target_021a2b90;
s32 Call_QueueWorkerCommand1();
s32 Call_QueueWorkerCommand2();
s32 Call_QueueWorkerCommand8();
s32 strcmp();
s32 DaysBetweenTransferDates();
s32 GetTransferPromptPayloadBuffer();
s32 FindTransferRecordSlot();
s8 * GetMessageString();
void * GetTransferRecordInPair();
void * GetActiveTransferEntry();
void * SelectTransferDialogSprites();
void * GetTransferBuffer_0220298c();
void ComputeRecordChecksum();
void ComputeSaveRecordChecksum();
void ConfigurePromptWindow_020386ec();
void MemClear();
void LoadTransferScreenAssets();
void GetTransferTimeRemaining();
void ReadTransferDateField();
void ValidateTransferRecordBuffers();
void RefreshTransferRecordList();
void SetTransferBrowserControlsVisibility();
void ConfigureTransferSelectionBindings();
void ShowTransferSelectionPreview();
void SetTransferPanelCallback();
void StartAlternateTransferPromptAction();
void SetTransferDialogText();
void ShowTransferMenuPrompt();
void DisableAllTransferSlots();
void SetTransferPromptEnabled();
void StartTransferPromptAnimation();
void LoadTransferRecordData();
void UpdateTransferNumberWidgets();
void ResetTransferStreamState();

void UpdateTransferSessionCheckState(void *arg0) {
    s32 temp_r1;
    s32 temp_r3_2;
    s32 var_ip;
    void *temp_r3;

    var_ip = 0;
    temp_r1 = M2C_FIELD(target_021a2b90, s32 *, 0xF64);
    temp_r3 = target_021a2b90 + 0xF64;
    switch (temp_r1) {
    case 2:
        var_ip = (M2C_FIELD(temp_r3, s32 *, 0x30) * 0x30) + (s32) (temp_r3 + 0x14B64);
        break;
    case 0:
        var_ip = (s32) (temp_r3 + 0x7C54);
        break;
    case 1:
        var_ip = (s32) (temp_r3 + 0xE948);
        break;
    }
    if (var_ip == 0) {
        return;
    }
    temp_r3_2 = M2C_FIELD(temp_r3, s32 *, 0x24);
    if (temp_r3_2 < 0) {
        return;
    }
    *(u8 *)((u8 *)var_ip + temp_r3_2) = 2;
    RefreshTransferRecordList(arg0, -1);
    M2C_FIELD(arg0, s8 *, 0x25DC) = 1;
}
