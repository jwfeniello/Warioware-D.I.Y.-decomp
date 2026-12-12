/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScenePanelVisibility ov024_021ef674_usa_m2c
#define SetControlVisibility target_0200ea20
#define SetScenePanelControlsVisibility target_021ef05c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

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

