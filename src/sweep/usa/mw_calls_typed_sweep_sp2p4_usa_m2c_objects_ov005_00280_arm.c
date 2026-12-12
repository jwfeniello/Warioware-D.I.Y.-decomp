/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveFlagC9BAndShowTransferPrompt ov005_021eb640_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptAnimationWithDigits ov005_021ec298_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptAnim5a00 ov005_021ec8c4_usa_m2c_objects_sweep_sp2p4_args
#define ChangeTransferStateWithArg_021ecc58 ov005_021ecc58_usa_m2c_objects_sweep_sp2p4_args
#define ChangeTransferState_021ecc78 ov005_021ecc78_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define HideTransferPromptAndRestart target_021fbd50
#define gNoCallback target_020bfc00
#define CommitSaveWithWorkerSync target_0202c25c
#define SetTransferSlotEnabled target_0220185c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK CommitSaveWithWorkerSync();
M2C_UNK SetTransferPanelCallback();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK gNoCallback;
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021a4d24;
extern M2C_UNK gSaveManagerHigh;
extern M2C_UNK target_022059b8;
extern M2C_UNK target_022059c0;
extern M2C_UNK target_02205a00;
extern M2C_UNK target_02205a18;
extern M2C_UNK target_02205a20;
extern M2C_UNK target_02205ad0;

void SaveFlagC9BAndShowTransferPrompt(void *arg0) {
    if (M2C_FIELD(&target_021a4d24, u8 *, 0xC9B) == 0) {
        M2C_FIELD(&target_021a4d24, u8 *, 0xC9B) = 1U;
        M2C_FIELD(&gSaveManagerHigh, s8 *, 0xB08) = 1;
        CommitSaveWithWorkerSync(&gSaveManager);
    }
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205ad0, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void StartTransferPromptAnimationWithDigits(void *arg0) {
    SetTransferSlotEnabled(arg0, 2, 0, 1);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205a20, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_02205a18, const Copy2 *, 0x0));
}

void StartTransferPromptAnim5a00(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205a00, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void ChangeTransferStateWithArg_021ecc58(void *arg0, M2C_UNK arg1) {
    HideTransferPromptAndRestart(arg0, arg1, M2C_FIELD(&target_022059c0, const Copy2 *, 0x0), 0);
}

void ChangeTransferState_021ecc78(void *arg0) {
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_022059b8, const Copy2 *, 0x0), 0);
}

