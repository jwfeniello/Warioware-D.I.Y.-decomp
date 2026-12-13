/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeTransferState_021e525c ov005_021e525c_usa_m2c_objects_sweep_sp2p4_args
#define ChangeTransferStateWithArg_021e53e0 ov005_021e53e0_usa_m2c_objects_sweep_sp2p4_args
#define CommitSaveAndStartTransferPrompt ov005_021e55ec_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptAnimationReset ov005_021e5c74_usa_m2c_objects_sweep_sp2p4_both
#define ChangeTransferStateAlt ov005_021e5d84_usa_m2c_objects_sweep_sp2p4_args
#define ResumeTransferPromptIfIdle ov005_021e6204_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define gNoCallback target_020bfc00
#define HideTransferPromptAndRestart target_021fbd50
#define StartTransferPromptAnimation target_02202800
#define CommitSaveWithWorkerSync target_0202c25c
#define CloseTransferDialog target_021ff514
#define gSaveManager target_021a2d24
#define gMpMgr target_021a2b34
#define IsChannelIdle target_0201dc28
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK CommitSaveWithWorkerSync();
M2C_UNK SetTransferPanelCallback();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK CloseTransferDialog();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK gNoCallback;
extern M2C_UNK gSaveManager;
extern M2C_UNK target_02205248;
extern M2C_UNK target_022055c8;
extern M2C_UNK target_02205ff0;
extern M2C_UNK target_02206038;
extern M2C_UNK target_02206078;
extern s32 target_021e5c74();
extern void *gMpMgr;
s32 IsChannelIdle();
s32 MarkTransferPromptRequestAndCheckIdle();

void ChangeTransferState_021e525c(void *arg0) {
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void ChangeTransferStateWithArg_021e53e0(void *arg0, M2C_UNK arg1) {
    HideTransferPromptAndRestart(arg0, arg1, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void CommitSaveAndStartTransferPrompt(void *arg0) {
    CommitSaveWithWorkerSync(&gSaveManager);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02206078, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void StartTransferPromptAnimationReset(void *arg0) {
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02206038, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void ChangeTransferStateAlt(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022055c8, const Copy2 *, 0x0), 1);
}

void ResumeTransferPromptIfIdle(void *arg0, s32 arg1) {
    if (MarkTransferPromptRequestAndCheckIdle() == 0) {
        return;
    }
    if (arg1 != 0) {
        CloseTransferDialog(arg0, 0);
        if (IsChannelIdle(gMpMgr) == 0) {
            return;
        }
    }
    if (M2C_FIELD(arg0, u8 *, 0x2551) == 0) {
        return;
    }
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205ff0, const Copy2 *, 0x0), 0);
    if (arg1 == 0) {
        return;
    }
    target_021e5c74(arg0);
}

