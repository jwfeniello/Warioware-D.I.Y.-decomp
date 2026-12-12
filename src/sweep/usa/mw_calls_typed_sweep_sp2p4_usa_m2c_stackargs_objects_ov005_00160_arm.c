/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPendingTransferAction ov005_021e7a80_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferPromptDialog_021e7d68 ov005_021e7d68_usa_m2c_stackargs_objects_sweep_sp2p4_both
#define SetTransferControlCallback_021e86fc ov005_021e86fc_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferChoiceMessage ov005_021e8788_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetTransferSlotEnabled target_0220185c
#define GetMessageString target_0200c3cc
#define StartTransferPromptWithSound target_021fb6cc
#define StartPendingTransferPromptAction target_021fc0dc
#define SetTransferDialogText target_021fc71c
#define StartTransferPromptIfEnabled target_021e6ce8
#define ResetControlCallbackState target_021fce5c
#define SetTransferSelectionAnimation target_021fce78
#define InitializeTransferPrompt target_021ffb5c
#define ResetTransferPromptFields target_021fff00
#define RefreshTransferPanelEntrySprites target_02201b00
#define StartTransferPromptAnimation target_02202800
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205d40;
extern M2C_UNK target_02205e70;
extern M2C_UNK target_02205ea8;
extern M2C_UNK target_02205f28;
extern s32 target_021a2760;
s8 * GetMessageString();
void StartTransferPromptIfEnabled();
void StartTransferPromptWithSound();
void StartPendingTransferPromptAction();
void SetTransferDialogText();
void target_021fcbf4();
void ResetControlCallbackState();
void SetTransferSelectionAnimation();
void InitializeTransferPrompt();
void ResetTransferPromptFields();
void SetTransferSlotEnabled();
void RefreshTransferPanelEntrySprites();
void StartTransferPromptAnimation();

void StartPendingTransferAction(void *arg0) {
    StartTransferPromptWithSound(arg0);
    StartPendingTransferPromptAction(arg0, M2C_FIELD(&target_02205d40, const Copy2 *, 0x0));
}

void ShowTransferPromptDialog_021e7d68(void *arg0) {
    s32 outgoing_0;

    StartTransferPromptWithSound(arg0);
    StartTransferPromptIfEnabled(arg0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    StartPendingTransferPromptAction(arg0, M2C_FIELD(&target_02205e70, const Copy2 *, 0x0));
    ResetTransferPromptFields(arg0);
    ResetControlCallbackState(arg0);
    outgoing_0 = -1;
    target_021fcbf4(arg0, 1U, 1, M2C_FIELD(arg0, s32 *, 0x25B8), outgoing_0);
    SetTransferSelectionAnimation(arg0, M2C_FIELD(arg0, s32 *, 0x25B8), 0, 1);
    SetTransferSlotEnabled(arg0, 1, 0, 1);
    SetTransferSlotEnabled(arg0, 3, 0, 1);
    SetTransferSlotEnabled(arg0, 4, 0, 1);
    M2C_FIELD(arg0, Copy2 *, 0x28d64) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xec8);
    SetTransferSlotEnabled(arg0, 2, 1, 0);
    SetTransferSlotEnabled(arg0, 2, 1, 1);
    SetTransferDialogText(arg0, GetMessageString(&target_021a2760, 0x7001F), 0);
}

void SetTransferControlCallback_021e86fc(s32 arg0) {
    InitializeTransferPrompt((void *) arg0, M2C_FIELD(&target_02205f28, const Copy2 *, 0x0));
}

void ShowTransferChoiceMessage(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r1;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x25E8);
    var_r1 = 0;
    switch (temp_r0) {
    case 1:
        var_r1 = 0x70035;
        break;
    case 0:
        var_r1 = 0x70037;
        break;
    }
    SetTransferDialogText(arg0, GetMessageString(&target_021a2760, var_r1), 0);
    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205ea8, const Copy2 *, 0x0));
}

