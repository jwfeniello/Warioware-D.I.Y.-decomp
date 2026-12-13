/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptAnim5128 ov005_021f6970_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptAnimG ov005_021f6c98_usa_m2c_objects_sweep_sp2p4_args
#define ShowTransferRecordScreen ov005_021f6d9c_usa_m2c_objects_sweep_sp2p4_args
#define EnableTransferSlot8 ov005_021f8098_usa_m2c_objects_sweep_sp2p4_args
#define EnableTransferSlot10 ov005_021f8138_usa_m2c_objects_sweep_sp2p4_args
#define EnableTransferSlot9 ov005_021f81e4_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferSlotEnabled target_0220185c
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPanelCallback target_021fbcd8
#define HideTransferPromptAndRestart target_021fbd50
#define StartTransferPromptAnimation target_02202800
#define gNoCallback target_020bfc00
#define LoadTransferScreenAssets target_021ef884
#define UpdateTransferRecordBuffers target_021f00d8
#define LoadTransferRecordData target_02202a90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK LoadTransferScreenAssets();
M2C_UNK UpdateTransferRecordBuffers();
M2C_UNK ShowTransferModePanelLayout();
M2C_UNK SetTransferPanelCallback();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK StartTransferPromptAnimation();
M2C_UNK LoadTransferRecordData();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_022050c8;
extern M2C_UNK target_02205128;
extern M2C_UNK target_02205440;
extern M2C_UNK target_02205448;
extern M2C_UNK target_022054e8;
extern M2C_UNK target_022054f8;

void StartTransferPromptAnim5128(M2C_UNK arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205128, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void StartTransferPromptAnimG(M2C_UNK arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022054f8, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void ShowTransferRecordScreen(M2C_UNK arg0) {
    LoadTransferRecordData(arg0, 0, 1);
    UpdateTransferRecordBuffers(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022054e8, const Copy2 *, 0x0), 0);
    LoadTransferScreenAssets(arg0, 1, 0);
}

void EnableTransferSlot8(void *arg0) {
    ShowTransferModePanelLayout(arg0, 0xA);
    SetTransferSlotEnabled(arg0, 7, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 1, 0);
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_022050c8, const Copy2 *, 0x0), 1);
}

void EnableTransferSlot10(void *arg0) {
    ShowTransferModePanelLayout(arg0, 0xA);
    SetTransferSlotEnabled(arg0, 7, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 1, 0);
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205448, const Copy2 *, 0x0), 1);
}

void EnableTransferSlot9(void *arg0) {
    ShowTransferModePanelLayout(arg0, 7);
    SetTransferSlotEnabled(arg0, 7, 0, 0);
    SetTransferSlotEnabled(arg0, 8, 0, 0);
    SetTransferSlotEnabled(arg0, 0xA, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 0, 0);
    SetTransferSlotEnabled(arg0, 9, 1, 0);
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205440, const Copy2 *, 0x0), 1);
}

