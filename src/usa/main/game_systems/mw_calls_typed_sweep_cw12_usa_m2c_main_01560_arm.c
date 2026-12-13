/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyPitchScale main_0203465c_usa_m2c_sweep_cw12_natural
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

u16 _s32_div_f();

s32 ApplyPitchScale(s32 arg0, s32 arg1) {
    s32 temp_r0;

    if (arg1 == 0) {
        return arg0;
    }
    temp_r0 = arg0 * arg1;
    if (arg1 > 0) {
        return arg0 + _s32_div_f(temp_r0, 0xC);
    }
    return arg0 + _s32_div_f(temp_r0, 0x18);
}

