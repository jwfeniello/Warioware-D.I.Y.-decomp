/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTransferRecordDisplay ov005_021f3868_usa_m2c_sweep_sp2p4_byte_s
#define UpdateTransferChoiceWidgets target_02201a5c
#define UpdateTransferRecordDigits_021f5654 target_021f5654
#define UpdateTransferRecordDigits_021f57c4 target_021f57c4
#define DrawSceneText_021f5970 target_021f5970
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 UpdateTransferRecordDigits_021f5654();
 UpdateTransferRecordDigits_021f57c4();
 DrawSceneText_021f5970();
 UpdateTransferChoiceWidgets();

void RefreshTransferRecordDisplay(void *arg0, s32 arg1) {
    s32 var_r4;

    var_r4 = 0;
    do {
        UpdateTransferChoiceWidgets(arg0, (var_r4 * 0x170) + (((void *)arg0) + 0x11EAC), 0, 1);
        var_r4 += 1;
    } while (var_r4 < 2);
    UpdateTransferChoiceWidgets(arg0, arg1, 1, 0);
    UpdateTransferRecordDigits_021f5654(arg0);
    UpdateTransferRecordDigits_021f57c4(arg0);
    DrawSceneText_021f5970(arg0);
}

