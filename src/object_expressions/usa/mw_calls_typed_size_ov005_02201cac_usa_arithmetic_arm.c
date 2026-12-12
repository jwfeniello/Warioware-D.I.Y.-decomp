/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferSelectionControlVisibility ov005_02201cac_usa_arithmetic
#define SetControlVisibility target_0200ea20
#define IsTransferReceiveModeActive target_021ea9f4
#define SeekControlAnimationToEnd target_0200e360
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SeekControlAnimationToEnd();
M2C_UNK SetControlVisibility();
M2C_UNK SetAnimationActive();
M2C_UNK SetEntryAnimation();
s32 IsTransferReceiveModeActive();

void SetTransferSelectionControlVisibility(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r1;
    s32 var_r7;

    var_r7 = 1;
    do {
        temp_r5 = var_r7 * 0x170;
        SetAnimationActive((arg0 + 0x45B4) + temp_r5, arg1);
        if (arg2 != 0) {
            SeekControlAnimationToEnd((arg0 + 0x45B4) + temp_r5);
        }
        if (arg1 == 0) {
            SetEntryAnimation((arg0 + 0x45B4) + temp_r5, 0, 0);
        }
        var_r7 += 1;
    } while (var_r7 < 3);
    if (IsTransferReceiveModeActive(arg0) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility((s32) (arg0 + 0x4724), var_r1);
    SetControlVisibility((s32) (arg0 + 0x4894), IsTransferReceiveModeActive(arg0));
}

