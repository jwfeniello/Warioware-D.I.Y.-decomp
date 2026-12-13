/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferWidgets4At94AC ov005_021fdb18_usa_m2c_sweep_sp2p4_byte_s
#define UpdateTransferChoiceWidgets target_02201a5c
/* NAMES END */
typedef unsigned int u32;

 UpdateTransferChoiceWidgets();

void ResetTransferWidgets4At94AC(void *arg0) {
    u32 var_r8;

    var_r8 = 0;
    do {
        UpdateTransferChoiceWidgets(arg0, (var_r8 * 0x170) + (((void *)arg0) + 0x94AC), 0, 1);
        var_r8 += 1;
    } while (var_r8 <= 3U);
}

