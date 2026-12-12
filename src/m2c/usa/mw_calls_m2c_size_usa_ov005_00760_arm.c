/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideTransferPanelControls3 ov005_02201c78_usa_m2c
#define HideTransferPanelControls4 ov005_02202574_usa_m2c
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

void HideTransferPanelControls3(s32 arg0) {
    s32 var_r7;

    var_r7 = 0;
    do {
        SetControlVisibility((var_r7 * 0x170) + (arg0 + 0x27A70), 0);
        var_r7 += 1;
    } while (var_r7 < 3);
}

void HideTransferPanelControls4(s32 arg0) {
    s32 var_r7;

    var_r7 = 0;
    do {
        SetControlVisibility((var_r7 * 0x170) + (arg0 + 0x27EC0), 0);
        var_r7 += 1;
    } while (var_r7 < 4);
}

