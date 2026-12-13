/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Copy32 target_02095540
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef s32 M2C_UNK;

M2C_UNK target_02086d08();
M2C_UNK Copy32();
s32 * target_02086d84();
s32 target_02086cb0();

s32 ov030_02225970_usa_refined(s32 *arg0, s32 arg1) {
    s32 var_r5 = arg0;
    s32 temp_r0;
    s32 var_r4;

    target_02086d08(1);
    temp_r0 = target_02086cb0();
    if (temp_r0 > 0) {
        var_r4 = 0;
        if (temp_r0 > 0) {
loop_2:
            if (var_r4 < arg1) {
                Copy32(target_02086d84((u16) var_r4), var_r5, 0xC0);
                var_r4 += 1;
                var_r5 += 0xC0;
                if (var_r4 < temp_r0) {
                    goto loop_2;
                }
            }
        }
    }
    target_02086d08(0);
    return temp_r0;
}

