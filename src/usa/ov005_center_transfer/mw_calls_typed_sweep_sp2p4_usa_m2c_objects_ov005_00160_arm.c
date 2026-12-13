/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferControlCallback_021e840c ov005_021e840c_usa_m2c_objects_sweep_sp2p4_args
#define ChangeTransferState_021e87f8 ov005_021e87f8_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferIdlePrompt ov005_021e88b8_usa_m2c_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define ConfigureSceneCallbacks_021e67f0 target_021e67f0
#define SetTransferPanelCallback target_021fbcd8
#define HideTransferPromptAndRestart target_021fbd50
#define SetTransferPromptCallback target_021fc004
#define DisableAllTransferSlots target_0220193c
#define StartTransferPromptAnimation target_02202800
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define IsTransferIdleFlagSet target_022028b8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK ConfigureSceneCallbacks_021e67f0();
M2C_UNK SetTransferPanelCallback();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK SetTransferPromptCallback();
M2C_UNK DisableAllTransferSlots();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205248;
extern M2C_UNK target_02205de8;
extern M2C_UNK target_02206020;
s32 MarkTransferPromptRequestAndCheckIdle();
s32 IsTransferIdleFlagSet();

void SetTransferControlCallback_021e840c(M2C_UNK arg0) {
    ConfigureSceneCallbacks_021e67f0(arg0, M2C_FIELD(&target_02205de8, const Copy2 *, 0x0));
}

void ChangeTransferState_021e87f8(M2C_UNK arg0) {
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void StartTransferIdlePrompt(void *arg0) {
    if (MarkTransferPromptRequestAndCheckIdle() == 0) {
        return;
    }
    if (IsTransferIdleFlagSet(arg0) == 0) {
        return;
    }
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02206020, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

