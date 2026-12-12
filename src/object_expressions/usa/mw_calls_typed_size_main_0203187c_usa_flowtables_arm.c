/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMicrogameObjectNameTaken main_0203187c_usa_flowtables
#define IsObjectSlotUsed target_02030964
#define strcmp target_020ab570
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

s32 IsObjectSlotUsed();
s32 strcmp();

s32 IsMicrogameObjectNameTaken(s32 arg0, M2C_UNK arg1, s32 arg2) {
    s32 var_r6;

    var_r6 = 0;
    while (var_r6 < 0xF) {
        if ((var_r6 != arg2) && (IsObjectSlotUsed(arg0, var_r6) != 0) && (strcmp((var_r6 * 0x88) + (arg0 + 0xB106), arg1) == 0)) {
            return 1;
        }
        var_r6 += 1;
    }
    return 0;
}

