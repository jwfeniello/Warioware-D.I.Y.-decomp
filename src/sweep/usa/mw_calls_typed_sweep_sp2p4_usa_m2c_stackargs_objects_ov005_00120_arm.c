/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferMessageResult ov005_021e7140_usa_m2c_stackargs_objects_sweep_sp2p4_both
#define ShowTransferMessageOrPrompt ov005_021e719c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferMessageOrSetCallback ov005_021e731c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetTransferControlCallback_021e7710 ov005_021e7710_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowMenuTransferMessage target_021e7218
#define StartTransferTransitionWithSound target_021faf08
#define gNoCallback target_020bfc00
#define ConfigureTransferCallbacksAndReset target_021e7a48
#define StartPendingTransferPromptAction target_021fc0dc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205ee8;
extern M2C_UNK target_02205f30;
void ShowMenuTransferMessage();
void ConfigureTransferCallbacksAndReset();
void StartTransferTransitionWithSound();
void StartPendingTransferPromptAction();

void HandleTransferMessageResult(void *arg0) {
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    if (M2C_FIELD(arg0, u8 *, 0x25B4) != 0) {
        ConfigureTransferCallbacksAndReset(arg0);
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x25AD) != 0) {
        ShowMenuTransferMessage(arg0);
        return;
    }
    StartTransferTransitionWithSound(arg0, M2C_FIELD(&target_02205f30, const Copy2 *, 0x0));
}

void ShowTransferMessageOrPrompt(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x25AD) != 0) {
        ShowMenuTransferMessage(arg0);
        return;
    }
    StartTransferTransitionWithSound(arg0, M2C_FIELD(&target_02205f30, const Copy2 *, 0x0));
}

void ShowTransferMessageOrSetCallback(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x25AE) = 0;
    if (M2C_FIELD(arg0, u8 *, 0x25AD) != 0) {
        ShowMenuTransferMessage(arg0);
        return;
    }
    StartTransferTransitionWithSound(arg0, M2C_FIELD(&target_02205f30, const Copy2 *, 0x0));
}

void SetTransferControlCallback_021e7710(s32 arg0) {
    StartPendingTransferPromptAction((void *) arg0, M2C_FIELD(&target_02205ee8, const Copy2 *, 0x0));
}

