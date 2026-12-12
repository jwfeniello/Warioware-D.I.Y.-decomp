/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampInt_02046814 main_02046814_usa_m2c
#define SetMenuControlsVisibility main_020463c0_usa_m2c
#define _s32_div_f target_020b3f68
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 SetControlVisibility();
s32 _s32_div_f();

void ClampInt_02046814(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void SetMenuControlsVisibility(void *arg0, s8 arg1, s16 arg2, s16 arg3) {
    s32 temp_r0;
    s32 var_r5;

    M2C_FIELD(arg0, s8 *, 0xC9) = arg1;
    M2C_FIELD(arg0, s16 *, 0xCE) = arg2;
    if (arg3 == -1) {
        var_r5 = _s32_div_f(0x80, M2C_FIELD(arg0, u16 *, 0x1A)) + 1;
        temp_r0 = _s32_div_f(0x60, M2C_FIELD(arg0, u16 *, 0x1C)) + 1;
        if (var_r5 < temp_r0) {
            var_r5 = temp_r0;
        }
        M2C_FIELD(arg0, s16 *, 0xD0) = (s16) var_r5;
        if ((s32) M2C_FIELD(arg0, s16 *, 0xD0) < 1) {
            M2C_FIELD(arg0, s16 *, 0xD0) = 1;
        }
        if ((s32) M2C_FIELD(arg0, s16 *, 0xD0) > 8) {
            M2C_FIELD(arg0, s16 *, 0xD0) = 8;
        }
    } else {
        M2C_FIELD(arg0, s16 *, 0xD0) = arg3;
    }
    SetControlVisibility(arg0, 1U);
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, u8 *, 0x21) = (u8) ((M2C_FIELD(arg0, u8 *, 0x21) & ~1) | 1);
    M2C_FIELD(arg0, s8 *, 0xCB) = 0;
}

