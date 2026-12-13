/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAndStartTransferPrompt ov005_021e8ed8_usa_m2c_objects_sweep_sp2p4_args
#define ChangeTransferState_021e8f34 ov005_021e8f34_usa_m2c_objects_sweep_sp2p4_args
#define OpenTransferMenuMessagePrompt ov005_021e9364_usa_m2c_objects_sweep_sp2p4_both
#define StartTransferPromptAnim5cc0 ov005_021e93ec_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptIfChannelIdle ov005_021e988c_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define gNoCallback target_020bfc00
#define StartTransferPromptWithSound target_021fb6cc
#define ResetTransferPromptTransition target_021e8818
#define OpenMenuMessage_021e8938 target_021e8938
#define HideTransferPromptAndRestart target_021fbd50
#define DisableAllTransferSlots target_0220193c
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
M2C_UNK ResetTransferPromptTransition();
M2C_UNK OpenMenuMessage_021e8938();
M2C_UNK StartTransferPromptWithSound();
M2C_UNK SetTransferPanelCallback();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK DisableAllTransferSlots();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205248;
extern M2C_UNK target_02205c70;
extern M2C_UNK target_02205c78;
extern M2C_UNK target_02205cc0;
extern M2C_UNK target_02205cd0;
extern M2C_UNK target_022063d8;
extern s32 gMpMgr;
s32 IsChannelIdle();
s32 MarkTransferPromptRequestAndCheckIdle();

void ResetAndStartTransferPrompt(void *arg0) {
    StartTransferPromptWithSound();
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022063d8, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void ChangeTransferState_021e8f34(M2C_UNK arg0) {
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void OpenTransferMenuMessagePrompt(void *arg0) {
    s32 temp_r0;

    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205cd0, const Copy2 *, 0x0), 0);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x25E8);
    switch (temp_r0) {
    case 0:
        ResetTransferPromptTransition(arg0);
        break;
    case 1:
        OpenMenuMessage_021e8938(arg0);
        break;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xd28);
    StartTransferPromptWithSound(arg0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void StartTransferPromptAnim5cc0(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205cc0, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void StartTransferPromptIfChannelIdle(void *arg0, s32 arg1) {
    if (MarkTransferPromptRequestAndCheckIdle() == 0) {
        return;
    }
    if ((arg1 != 0) && (IsChannelIdle(gMpMgr) == 0)) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x2551) == 0) {
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205c78, const Copy2 *, 0x0), 0);
    if (arg1 != 0) {
        SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205c70, const Copy2 *, 0x0), 0);
    }
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

