/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferPromptWithCallback ov005_021e3e84_usa_m2c_objects_sweep_sp2p4_both
#define gNoCallback target_020bfc00
#define ResetMenuSoundState target_02005f8c
#define SetTransferPromptCallback target_021fc004
#define UpdateTransferChoiceWidgets target_02201a5c
#define ConfigureTransferTransition target_0220276c
#define gSound target_020ca010
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK ResetMenuSoundState();
M2C_UNK target_0204020c();
M2C_UNK SetTransferPromptCallback();
M2C_UNK UpdateTransferChoiceWidgets();
M2C_UNK ConfigureTransferTransition();
extern M2C_UNK gNoCallback;
extern M2C_UNK gSound;
extern M2C_UNK target_022061b8;

void ShowTransferPromptWithCallback(void *arg0, s32 arg1) {
    target_0204020c(arg0 + 0x191F4);
    if (arg1 != 0) {
        UpdateTransferChoiceWidgets(arg0, arg1, 1, 1);
    }
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_022061b8, const Copy2 *, 0x0), 0, 1, 1);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    ResetMenuSoundState(&gSound, 0x10);
}

