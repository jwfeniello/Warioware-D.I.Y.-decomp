/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StrChr main_020ab6b8_usa_m2c_records_sweep_sp2p4_byte
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;

s32 StrChr(s8 *arg0, s32 arg1) {
    s8 *var_r0;
    s8 temp_r1;
    s8 var_r2;

    var_r2 = *arg0;
    var_r0 = ((void *)arg0) + 1;
    temp_r1 = (s8) arg1;
    if (var_r2 != 0) {
loop_1:
        if (var_r2 == temp_r1) {
            return ((void *)var_r0) - 1;
        }
        var_r2 = *var_r0;
        var_r0 += 1;
        if (var_r2 == 0) {
            goto block_4;
        }
        goto loop_1;
    }
block_4:
    if (temp_r1 != 0) {
        return 0;
    }
    return ((void *)var_r0) - 1;
}

