/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferPromptDefault ov005_021f9400_usa_m2c_objects_sweep_sp2p4_args
#define ShowTransferPromptWithArg ov005_021f9590_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferChannelPrompt ov005_021f95d0_usa_m2c_objects_sweep_sp2p4_args
#define FinishTransferPromptWhenIdle ov005_021f9cb0_usa_m2c_objects_sweep_sp2p4_args
#define ShowTransferPromptAlt ov005_021f9d10_usa_m2c_objects_sweep_sp2p4_args
#define HideTransferPromptAndRestart target_021fbd50
#define SetTransferSlotEnabled target_0220185c
#define MemCopyAsm target_020956d8
#define GetInnerField94 target_020265a4
#define HideTransferPromptControls target_020387d4
#define SetTransferPromptCallback target_021fc004
#define StartTransferPromptAction target_021fc26c
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
#define gNoCallback target_020bfc00
#define IsChannelIdle target_0201dc28
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_Call02021df4 target_020265b0
#define ForwardLidCall_020265d0 target_020265d0
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK HideTransferPromptControls();
M2C_UNK MemCopyAsm();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK SetTransferPromptCallback();
M2C_UNK StartTransferPromptAction();
M2C_UNK QueueTransferChannelRequest();
M2C_UNK QueueTransferChannelItem();
M2C_UNK SetTransferSlotEnabled();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205140;
extern M2C_UNK target_02205320;
extern M2C_UNK target_022057d8;
extern s32 target_021a2b34;
extern void *target_021a2b90;
s32 IsChannelIdle();
s32 GetTransferContext_020263b8();
s32 GetInnerField94();
s32 Transfer_Call02021df4();
s32 ForwardLidCall_020265d0();
s32 MarkTransferPromptRequestAndCheckIdle();

void ShowTransferPromptDefault(void *arg0) {
    SetTransferSlotEnabled(arg0, 2, 0, 0);
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205140, const Copy2 *, 0x0), 0);
}

void ShowTransferPromptWithArg(void *arg0, M2C_UNK arg1) {
    SetTransferSlotEnabled(arg0, 2, 0, 0);
    HideTransferPromptAndRestart(arg0, arg1, M2C_FIELD(&target_02205140, const Copy2 *, 0x0), 0);
}

void StartTransferChannelPrompt(void *arg0) {
    s32 temp_r4;

    StartTransferPromptAction(arg0, M2C_FIELD(&target_022057d8, const Copy2 *, 0x0));
    temp_r4 = GetTransferContext_020263b8();
    MemCopyAsm(GetInnerField94(), (s32) (target_021a2b90 + 0x5C), 0xC);
    if ((Transfer_Call02021df4(temp_r4, target_021a2b90 + 0x68) == 0) && (ForwardLidCall_020265d0(temp_r4, target_021a2b90 + 0x68) == 0)) {
        MemCopyAsm(GetInnerField94(temp_r4), (s32) (target_021a2b90 + 0x68), 0xC);
    }
    QueueTransferChannelRequest(arg0, 0, target_021a2b90 + 0x5C, 0xC);
    QueueTransferChannelItem(arg0, 0, target_021a2b90 + 0x74, 0xC);
}

void FinishTransferPromptWhenIdle(void *arg0) {
    if (MarkTransferPromptRequestAndCheckIdle() == 0) {
        return;
    }
    if (IsChannelIdle(target_021a2b34) == 0) {
        return;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2534) < 0x3C) {
        return;
    }
    HideTransferPromptControls(arg0);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void ShowTransferPromptAlt(void *arg0) {
    SetTransferSlotEnabled(arg0, 2, 0, 0);
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205320, const Copy2 *, 0x0), 0);
}

