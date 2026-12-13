/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferPromptIfReady ov005_021ecc98_usa_m2c
#define SetTransferSlotEnabled target_0220185c
#define ResetTransferWidgetsAndRefresh target_021ff318
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 SetTransferSlotEnabled();
extern s32 target_021a2b84;
s32 ResetTransferWidgetsAndRefresh();

void UpdateTransferPromptIfReady(void *arg0, s32 arg1) {
    M2C_UNK var_r2;

    if (ResetTransferWidgetsAndRefresh(arg0, arg1, 0) == 0) {
        return;
    }
    if ((s32) target_021a2b84 >= 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    SetTransferSlotEnabled(arg0, 2, var_r2, 0);
}

