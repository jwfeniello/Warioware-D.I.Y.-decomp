/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeTransferStateWithArg_021ea4cc ov005_021ea4cc_usa_m2c_objects_sweep_sp2p4_args
#define SaveFlagC98AndShowTransferPrompt ov005_021ea814_usa_m2c_objects_sweep_sp2p4_args
#define CommitSaveWithWorkerSync target_0202c25c
#define SetTransferPanelCallback target_021fbcd8
#define HideTransferPromptAndRestart target_021fbd50
#define StartTransferPromptAnimation target_02202800
#define gNoCallback target_020bfc00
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
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK gNoCallback;
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021a4d24;
extern M2C_UNK gSaveManagerHigh;
extern M2C_UNK target_02205248;
extern M2C_UNK target_02205b98;

void ChangeTransferStateWithArg_021ea4cc(void *arg0, M2C_UNK arg1) {
    HideTransferPromptAndRestart(arg0, arg1, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void SaveFlagC98AndShowTransferPrompt(void *arg0) {
    if (M2C_FIELD(&target_021a4d24, u8 *, 0xC98) == 0) {
        M2C_FIELD(&target_021a4d24, u8 *, 0xC98) = 1U;
        M2C_FIELD(&gSaveManagerHigh, s8 *, 0xB08) = 1;
        CommitSaveWithWorkerSync(&gSaveManager);
    }
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205b98, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

