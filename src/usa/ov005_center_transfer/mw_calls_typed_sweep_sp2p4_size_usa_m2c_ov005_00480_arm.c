/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferGridControlsVisible ov005_021f473c_usa_m2c_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 SetControlVisibility();

void SetTransferGridControlsVisible(void *arg0, s32 arg1) {
    s32 var_r7;
    s32 var_r8;

    var_r7 = 0;
    do {
        var_r8 = 0;
loop_2:
        SetControlVisibility((var_r8 * 0x170) + ((var_r7 * 0x2E0) + (((void *)arg0) + 0x13F24)), arg1);
        var_r8 += 1;
        if (var_r8 < 2) {
            goto loop_2;
        }
        var_r7 += 1;
    } while (var_r7 < 2);
}

