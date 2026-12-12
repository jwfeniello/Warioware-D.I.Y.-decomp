/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferButtonDialog ov005_021e68d8_usa_m2c_bulk_sweep_sp2p4_value_0_s
#define SetTransferSlotEnabled target_0220185c
#define SetTransferPanelCallback target_021fbcd8
#define SetTransferDialogText target_021fc71c
#define SetTransferSelectionAnimation target_021fce78
#define SetTransferSelectionControlVisibility target_02201cac
#define StartTransferPromptAnimation target_02202800
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ConfigureSceneCallbacks_021e6860 target_021e6860
#define gNoCallback target_020bfc00_a902
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK SetTransferPanelCallback();
M2C_UNK SetTransferDialogText();
M2C_UNK target_021fcbf4();
M2C_UNK SetTransferSelectionAnimation();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK SetTransferSelectionControlVisibility();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK gMessageBank;
s32 GetMessageString();
void ConfigureSceneCallbacks_021e6860();

void ShowTransferButtonDialog(void *arg0) {
    extern const Copy2 gNoCallback;
    extern const Copy2 target_02205668_a902;
    s32 var_r1;

    StartTransferPromptAnimation(arg0, gNoCallback);
    SetTransferSlotEnabled(arg0, 1, 1, 1);
    SetTransferSlotEnabled(arg0, 3, 1, 1);
    SetTransferSlotEnabled(arg0, 4, 1, 1);
    if (M2C_FIELD(arg0, u8 *, 0x25A8) != 0) {
        SetTransferPanelCallback(arg0, target_02205668_a902, 0);
        return;
    }
    ConfigureSceneCallbacks_021e6860(arg0);
    target_021fcbf4(arg0, 0, M2C_FIELD(arg0, u8 *, 0x25AA), M2C_FIELD(arg0, s32 *, 0x25D0), M2C_FIELD(arg0, s32 *, 0x25D4));
    SetTransferSelectionAnimation(arg0, M2C_FIELD(arg0, s32 *, 0x25CC), 0, 0);
    SetTransferSelectionControlVisibility(arg0, 0, 1);
    if (M2C_FIELD(arg0, u8 *, 0x25AA) != 0) {
        var_r1 = 0x7000D;
    } else {
        var_r1 = 0x7000E;
    }
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, var_r1), 0);
}

