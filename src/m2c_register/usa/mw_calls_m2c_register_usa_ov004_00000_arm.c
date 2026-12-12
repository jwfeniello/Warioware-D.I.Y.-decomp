/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMenuTransitionPanels ov004_021e27e0_usa_m2c_register
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define HandleMenuButtonAction target_021e5594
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
 MoveControlToControl();
 HandleMenuButtonAction();

void SetUpMenuTransitionPanels(u8 *arg0, u8 arg1) {
    u8 *var_r5;
    u8 var_r4;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;

    var_r5 = arg0;
    temp_r0 = M2C_FIELD(var_r5, u8 *, 0x2B3C);
    var_r4 = arg1;
    if (temp_r0 == 0) {
        SetControlVisibility(var_r5 + 0x15B10, 0U);
        SetControlVisibility(var_r5 + 0x163B0, 0U);
        SetControlVisibility(var_r5 + 0x16970, 0U);
    } else if (temp_r0 != 1) {
        SetControlVisibility(var_r5 + 0x16970, 0U);
    }
    temp_r0_2 = M2C_FIELD(var_r5, u8 *, 0x2B3D);
    if (temp_r0_2 == 0) {
        SetControlVisibility(var_r5 + 0x15C80, 0U);
        SetControlVisibility(var_r5 + 0x16520, 0U);
        SetControlVisibility(var_r5 + 0x16AE0, 0U);
    } else if (temp_r0_2 != 1) {
        SetControlVisibility(var_r5 + 0x16AE0, 0U);
    }
    temp_r0_3 = M2C_FIELD(var_r5, u8 *, 0x2B3B);
    if ((temp_r0_3 == 0) || ((u32) temp_r0_3 >= 0x19U)) {
        SetControlVisibility(var_r5 + 0x16800, 0U);
    }
    switch (var_r4) {
    case 0:
        MoveControlToControl(var_r5 + 0x16690, var_r5 + 0x159A0);
        break;
    case 1:
        MoveControlToControl(var_r5 + 0x16690, var_r5 + 0x15B10);
        break;
    case 2:
        MoveControlToControl(var_r5 + 0x16690, var_r5 + 0x15C80);
        break;
    }
    HandleMenuButtonAction(var_r5, var_r4);
}

