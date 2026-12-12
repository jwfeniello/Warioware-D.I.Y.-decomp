/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetModeIndicatorControlsVisibility ov005_021fa520_usa_m2c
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

void SetModeIndicatorControlsVisibility(s32 arg0, s32 arg1) {
    s32 var_r6;

    var_r6 = 0;
    do {
        SetControlVisibility((void *) ((var_r6 * 0x170) + (arg0 + 0x32C4)), arg1);
        var_r6 += 1;
    } while (var_r6 < 3);
}

