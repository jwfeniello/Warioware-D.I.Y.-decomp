/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferChoiceWidgets5To6 ov005_021e8744_usa_m2c_sweep_sp2p4_byte_s
#define UpdateTransferChoiceWidgets target_02201a5c
/* NAMES END */
typedef unsigned int u32;

 UpdateTransferChoiceWidgets();

void ResetTransferChoiceWidgets5To6(void *arg0) {
    u32 var_r8;

    var_r8 = 5;
    do {
        UpdateTransferChoiceWidgets(arg0, (var_r8 * 0x170) + (((void *)arg0) + 0x6E74), 0, 1);
        var_r8 += 1;
    } while (var_r8 <= 6U);
}

