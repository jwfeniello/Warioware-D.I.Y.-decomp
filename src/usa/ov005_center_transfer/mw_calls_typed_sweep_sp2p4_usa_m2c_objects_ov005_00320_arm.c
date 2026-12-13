/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceTransferPromptIfReady ov005_021ee34c_usa_m2c_objects_sweep_sp2p4_args
#define ReplaceTransferPromptIfFlagged ov005_021ee398_usa_m2c_objects_sweep_sp2p4_args
#define EnableTransferSlotAndAnimatePrompt ov005_021ee3dc_usa_m2c_objects_sweep_sp2p4_args
#define ShowTransferTransitionWithSoundA ov005_021eebc0_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferDigitPromptAnimation ov005_021eecdc_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferSlotEnabled target_0220185c
#define gNoCallback target_020bfc00
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define BeginTransferPromptTransition target_021ee264
#define ReplaceTransferPromptCallback target_021fc664
#define ResetMenuSoundState target_02005f8c
#define StartTransferPromptWithSound target_021fb6cc
#define SetTransferPromptCallback target_021fc004
#define DisableAllTransferSlots target_0220193c
#define ConfigureTransferTransition target_0220276c
#define UpdateTransferNumberWidgets target_02202f1c
#define gSound target_020ca010
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK ResetMenuSoundState();
M2C_UNK StartTransferPromptWithSound();
M2C_UNK SetTransferPanelCallback();
M2C_UNK SetTransferPromptCallback();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK DisableAllTransferSlots();
M2C_UNK ConfigureTransferTransition();
M2C_UNK StartTransferPromptAnimation();
M2C_UNK UpdateTransferNumberWidgets();
extern M2C_UNK gNoCallback;
extern M2C_UNK gSound;
extern M2C_UNK target_02205160;
extern M2C_UNK target_02205870;
extern M2C_UNK target_02205910;
extern M2C_UNK target_02205918;
extern M2C_UNK target_02205920;
extern M2C_UNK target_02205930;
extern M2C_UNK target_022063e0;
extern s32 BeginTransferPromptTransition();
s32 ReplaceTransferPromptCallback();

void AdvanceTransferPromptIfReady(void *arg0) {
    if ((ReplaceTransferPromptCallback(arg0, M2C_FIELD(&target_02205930, const Copy2 *, 0x0)) != 0) && (M2C_FIELD(arg0, u8 *, 0x2551) != 0)) {
        StartTransferPromptWithSound(arg0);
        BeginTransferPromptTransition(arg0, M2C_FIELD(&target_02205160, const Copy2 *, 0x0));
    }
}

void ReplaceTransferPromptIfFlagged(void *arg0) {
    if ((ReplaceTransferPromptCallback(arg0, M2C_FIELD(&target_02205920, const Copy2 *, 0x0)) != 0) && (M2C_FIELD(arg0, u8 *, 0x2551) != 0)) {
        BeginTransferPromptTransition(arg0, M2C_FIELD(&target_02205918, const Copy2 *, 0x0));
    }
}

void EnableTransferSlotAndAnimatePrompt(void *arg0) {
    SetTransferSlotEnabled(arg0, 2, 1, 1);
    SetTransferSlotEnabled(arg0, 5, 0, 1);
    SetTransferSlotEnabled(arg0, 6, 0, 1);
    SetTransferSlotEnabled(arg0, 7, 0, 1);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205910, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

void ShowTransferTransitionWithSoundA(void *arg0) {
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_022063e0, const Copy2 *, 0x0), 0, 1, 1);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    ResetMenuSoundState(&gSound, 0x10);
}

void StartTransferDigitPromptAnimation(void *arg0) {
    UpdateTransferNumberWidgets(arg0, 0);
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205870, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}

