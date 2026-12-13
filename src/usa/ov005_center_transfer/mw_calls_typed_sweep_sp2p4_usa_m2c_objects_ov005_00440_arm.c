/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptAnim5720 ov005_021f1b8c_usa_m2c_objects_sweep_sp2p4_args
#define PlayTransferPromptSequenceA ov005_021f1bc0_usa_m2c_objects_sweep_sp2p4_args
#define ShowTransferSelectionMessage ov005_021f2088_usa_m2c_objects_sweep_sp2p4_args
#define LoadTransferScreenAndPrompt56b0 ov005_021f2230_usa_m2c_objects_sweep_sp2p4_args
#define LoadTransferScreenAndPrompt55d0 ov005_021f2260_usa_m2c_objects_sweep_sp2p4_args
#define LoadTransferScreenAndPrompt56a0 ov005_021f2290_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define gNoCallback target_020bfc00
#define LoadTransferScreenAssets target_021ef884
#define StartTransferPromptAnimation target_02202800
#define ConfigureTransferSelectionBindings target_021f9d50
#define SetTransferDialogText target_021fc71c
#define DisableAllTransferSlots target_0220193c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK LoadTransferScreenAssets();
M2C_UNK ConfigureTransferSelectionBindings();
M2C_UNK SetTransferPanelCallback();
M2C_UNK SetTransferDialogText();
M2C_UNK DisableAllTransferSlots();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK gNoCallback;
extern M2C_UNK gMessageBank;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_022055d0;
extern M2C_UNK target_022056a0;
extern M2C_UNK target_022056b0;
extern M2C_UNK target_02205718;
extern M2C_UNK target_02205720;
extern M2C_UNK target_02205760;
extern s32 target_021a2b80;
s32 GetMessageString();

void StartTransferPromptAnim5720(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205720, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void PlayTransferPromptSequenceA(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205718, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205760, const Copy2 *, 0x0), 0);
}

void ShowTransferSelectionMessage(void *arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3) {
    target_021a2b80 = 0;
    ConfigureTransferSelectionBindings(arg0, 1, arg1, arg2, arg3, M2C_FIELD(&target_02204fa0, const Copy2 *, 0x738), M2C_FIELD(&gNoCallback, const Copy2 *, 0x0), M2C_FIELD(&target_02204fa0, const Copy2 *, 0x730), M2C_FIELD(&target_02204fa0, const Copy2 *, 0x610), M2C_FIELD(&target_02204fa0, const Copy2 *, 0x720));
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, 0x7002C), 0);
}

void LoadTransferScreenAndPrompt56b0(void *arg0) {
    LoadTransferScreenAssets(arg0, 1, 0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022056b0, const Copy2 *, 0x0), 0);
}

void LoadTransferScreenAndPrompt55d0(void *arg0) {
    LoadTransferScreenAssets(arg0, 0, 0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022055d0, const Copy2 *, 0x0), 0);
}

void LoadTransferScreenAndPrompt56a0(void *arg0) {
    LoadTransferScreenAssets(arg0, 1, 0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022056a0, const Copy2 *, 0x0), 0);
}

