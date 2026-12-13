/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPendingTransferAction ov005_021e7a80_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferPromptDialog_021e7d68 ov005_021e7d68_usa_m2c_stackargs_objects_sweep_sp2p4_both
#define SetTransferControlCallback_021e86fc ov005_021e86fc_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferChoiceMessage ov005_021e8788_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetTransferSlotEnabled target_0220185c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define StartTransferPromptWithSound target_021fb6cc
#define StartPendingTransferPromptAction target_021fc0dc
#define SetTransferDialogText target_021fc71c
#define gNoCallback target_020bfc00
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
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205d40;
extern M2C_UNK target_02205e70;
extern M2C_UNK target_02205ea8;
extern M2C_UNK target_02205f28;
extern s32 gMessageBank;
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
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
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
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, 0x7001F), 0);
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
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, var_r1), 0);
    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205ea8, const Copy2 *, 0x0));
}

