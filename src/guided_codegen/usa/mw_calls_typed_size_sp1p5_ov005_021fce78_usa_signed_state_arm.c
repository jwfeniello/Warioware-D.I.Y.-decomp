/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferSelectionAnimation ov005_021fce78_usa_signed_state
#define SetEntryAnimation target_02011960
#define SetAnimationTotalDuration target_0200ac00
#define UpdateTransferChoiceWidgets target_02201a5c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK SetAnimationTotalDuration();
M2C_UNK SetEntryAnimation();
M2C_UNK UpdateTransferChoiceWidgets();

void SetTransferSelectionAnimation(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK var_r1;
    s32 temp_r1;
    s32 temp_r4;
    s32 var_r6;
    s32 var_r7;

    var_r6 = 0;
    switch (arg1) {
    case 0:
        break;
    case 2:
        var_r6 = 2;
        break;
    case 1:
        var_r6 = 1;
        break;
    }
    var_r7 = 0;
    do {
        if (arg3 != 0) {
            var_r1 = 2;
        } else {
            var_r1 = 0;
        }
        SetEntryAnimation((var_r7 * 0x170) + (arg0 + 0x1054C), var_r1, 0);
        var_r7 += 1;
    } while (var_r7 <= 2);
    temp_r1 = arg0 + 0x1054C;
    if (arg2 != 0) {
        UpdateTransferChoiceWidgets(arg0, (var_r6 * 0x170) + temp_r1, 1, 1);
    } else {
        temp_r4 = (var_r6 * 0x170) + temp_r1;
        SetEntryAnimation(temp_r4, 1, 0);
        SetAnimationTotalDuration(temp_r4 + 0xC8);
    }
    M2C_FIELD(arg0, u8 *, 0x10494) = (u8) ((M2C_FIELD(arg0, u8 *, 0x10494) & ~0x80) | (((u32)arg3 << 31) >> 24));
}
