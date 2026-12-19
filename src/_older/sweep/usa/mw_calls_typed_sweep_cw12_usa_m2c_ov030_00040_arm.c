/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConvNetMask ov030_0220ebfc_usa_m2c_sweep_cw12_natural
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 ConvNetMask(u8 arg0) {
    s32 temp_r1;
    s32 var_r0;
    u32 var_r3;

    temp_r1 = 0x20 - arg0;
    var_r3 = -1U;
    var_r0 = 0;
    if (temp_r1 > 0) {
        do {
            var_r0 += 1;
            var_r3 *= 2;
        } while (var_r0 < temp_r1);
    }
    return ((var_r3 << 0x18) & 0xFF000000) | (((var_r3 << 8) & 0xFF0000) | ((u8) (var_r3 >> 0x18) | ((var_r3 >> 8) & 0xFF00)));
}

