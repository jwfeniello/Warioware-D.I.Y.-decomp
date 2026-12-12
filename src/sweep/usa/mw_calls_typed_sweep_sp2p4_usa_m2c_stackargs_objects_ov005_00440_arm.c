/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferModeSlotsDialog ov005_021f1c24_usa_m2c_stackargs_objects_sweep_sp2p4_both
#define HideTransferPanelAndLoadAssets ov005_021f2004_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define HideControlAndBeginTransition ov005_021f2058_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SendTransferSaveData ov005_021f24b0_usa_m2c_stackargs_objects_sweep_sp2p4_both
#define SetTransferPromptCallbackOffset ov005_021f2d50_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetTransferSlotEnabled target_0220185c
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define StartTransferPromptAnimation target_02202800
#define GetTransferContext_020263b8 target_020263b8
#define gMessageBank target_021a2760
#define Call_QueueWorkerCommand8 target_0202686c
#define GetMessageString target_0200c3cc
#define DrawTransferMessageText target_021e452c
#define LoadTransferScreenAssets target_021ef884
#define BeginTransferSelectionTransition target_021ef9ec
#define ShowTransferEntryPanel target_021f17ec
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define DisableAllTransferSlots target_0220193c
#define ShowTransferModeIndicator target_0220356c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK * GetTransferContext_020263b8();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_022056e0;
extern s32 gMessageBank;
extern void *target_021a2b90;
s32 Call_QueueWorkerCommand8();
s8 * GetMessageString();
void SetControlVisibility();
void DrawTransferMessageText();
void LoadTransferScreenAssets();
void BeginTransferSelectionTransition();
void ShowTransferEntryPanel();
void SetTransferPromptCallback();
void SetTransferDialogText();
void SetTransferSlotEnabled();
void DisableAllTransferSlots();
void StartTransferPromptAnimation();
void ShowTransferModeIndicator();

void ShowTransferModeSlotsDialog(void *arg0) {
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, 0x7000A), 0);
    DisableAllTransferSlots(arg0);
    SetTransferSlotEnabled(arg0, 0xF, 1, 1);
    SetTransferSlotEnabled(arg0, 0x16, 1, 1);
    M2C_FIELD(arg0, Copy2 *, 0x28dcc) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x770);
    M2C_FIELD(arg0, Copy2 *, 0x28e04) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x5d8);
    M2C_FIELD(arg0, s32 *, 0x25E0) = 0;
    SetTransferSlotEnabled(arg0, 0x14, 1, 1);
    SetTransferSlotEnabled(arg0, 0x15, 0, 1);
    SetTransferSlotEnabled(arg0, 0x16, 0, 1);
    ShowTransferModeIndicator(arg0, 1, 0);
    DrawTransferMessageText(arg0, 0x7009D, 0x7009B);
}

void HideTransferPanelAndLoadAssets(void *arg0) {
    SetControlVisibility(arg0 + 0x31EC, 0);
    LoadTransferScreenAssets(arg0, 1, 0);
    ShowTransferEntryPanel(arg0, 1, 0, 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void HideControlAndBeginTransition(s32 arg0) {
    SetControlVisibility(arg0 + 0x31EC, 0);
    BeginTransferSelectionTransition((void *) arg0, M2C_FIELD(&target_022056e0, const Copy2 *, 0x0));
}

void SendTransferSaveData(void *arg0) {
    u8 *outgoing_0;
    s32 *temp_r0;
    s32 temp_r4;

    temp_r0 = GetTransferContext_020263b8();
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x4B1B8);
    outgoing_0 = target_021a2b90 + 0x1D68;
    Call_QueueWorkerCommand8((s32) temp_r0, arg0 + 0x39FB4, temp_r4, 0, outgoing_0);
    M2C_FIELD(arg0, s32 *, 0x2614) = temp_r4;
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x6d8);
}

void SetTransferPromptCallbackOffset(void *arg0) {
    Copy2 local_0_2;

    void *temp_r2;

    temp_r2 = target_021a2b90 + 0xF64;
    if (M2C_FIELD(temp_r2, u8 *, 0xE2C) != 0) {
        M2C_FIELD(temp_r2, s8 *, 0xE2F) = 1;
    }
    (*(s32 *)&local_0_2.word[0]) = M2C_FIELD(&target_02204fa0, s32 *, 0xC40);
    (*(s32 *)&local_0_2.word[1]) = M2C_FIELD(&target_02204fa0, s32 *, 0xC44) - 0x70;
    SetTransferPromptCallback(arg0, 1, local_0_2);
}

