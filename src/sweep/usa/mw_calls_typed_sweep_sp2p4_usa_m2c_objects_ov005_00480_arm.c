/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishTransferPromptWithSound ov005_021f5ec0_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptAnim5db8 ov005_021f5fd4_usa_m2c_objects_sweep_sp2p4_args
#define PlayTransferPromptSequenceB ov005_021f6008_usa_m2c_objects_sweep_sp2p4_args
#define ShowTransferTransitionWithSoundB ov005_021f6660_usa_m2c_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define SetTransferPromptCallback target_021fc004
#define PlaySoundEffectAlt target_02005bb0
#define ResetMenuSoundState target_02005f8c
#define HideTransferPromptControls target_020387d4
#define DisableAllTransferSlots target_0220193c
#define ConfigureTransferTransition target_0220276c
#define CheckTransferPromptState target_021fc1f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK PlaySoundEffectAlt();
M2C_UNK ResetMenuSoundState();
M2C_UNK HideTransferPromptControls();
M2C_UNK SetTransferPanelCallback();
M2C_UNK SetTransferPromptCallback();
M2C_UNK DisableAllTransferSlots();
M2C_UNK ConfigureTransferTransition();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_02205760;
extern M2C_UNK target_02205db8;
extern M2C_UNK target_02205df0;
extern M2C_UNK target_02206298;
s32 CheckTransferPromptState();

void FinishTransferPromptWithSound(void *arg0) {
    if (CheckTransferPromptState() != 0) {
        return;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2534) < 0x3C) {
        return;
    }
    HideTransferPromptControls(arg0);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    PlaySoundEffectAlt(arg0 + 0x4BB80, 0xF);
}

void StartTransferPromptAnim5db8(M2C_UNK arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205db8, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void PlayTransferPromptSequenceB(M2C_UNK arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205df0, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205760, const Copy2 *, 0x0), 0);
}

void ShowTransferTransitionWithSoundB(void *arg0) {
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02206298, const Copy2 *, 0x0), 0, 1, 1);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    ResetMenuSoundState(&target_020ca010, 0x10);
}

