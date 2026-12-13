/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetModeIndicatorControlsVisibility ov005_021fa520_usa_m2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 SetControlVisibility();

void SetModeIndicatorControlsVisibility(s32 arg0, s32 arg1) {
    s32 var_r6;

    var_r6 = 0;
    do {
        SetControlVisibility((void *) ((var_r6 * 0x170) + (arg0 + 0x32C4)), arg1);
        var_r6 += 1;
    } while (var_r6 < 3);
}

