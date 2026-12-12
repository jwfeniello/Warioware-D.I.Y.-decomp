/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScenePanelVisibility ov024_021ef674_usa_m2c
#define SetControlVisibility target_0200ea20
#define SetScenePanelControlsVisibility target_021ef05c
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
 SetScenePanelControlsVisibility();

void SetScenePanelVisibility(s32 arg0, s32 arg1) {
    s32 var_r7;

    SetControlVisibility(arg0 + 0x43608);
    SetControlVisibility(arg0 + 0x43778, arg1);
    if (arg1 != 0) {
        SetScenePanelControlsVisibility(arg0);
        return;
    }
    var_r7 = 0;
    do {
        SetControlVisibility((var_r7 * 0x170) + (arg0 + 0x42D68), 0);
        var_r7 += 1;
    } while (var_r7 < 3);
}

