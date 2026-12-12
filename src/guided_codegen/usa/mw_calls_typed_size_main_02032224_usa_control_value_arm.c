/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsPaintLayerNonEmpty main_02032224_usa_control_value
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

s32 IsPaintLayerNonEmpty(s32 arg0, s32 arg1) {
    u32 var_r1;
    s32 temp_r0;
    s32 *var_r2;

    if ((arg1 < 0) || (arg1 >= 4)) {
        return 0;
    }
    var_r2 = arg0 + 0x100 + (arg1 * 0xC00);
    var_r1 = 0;
    while (var_r1 < 0x300U) {
        temp_r0 = *var_r2;
        var_r2++;
        if (temp_r0 != 0) {
            return 1;
        }
        var_r1 += 1;
    }
    return 0;
}
