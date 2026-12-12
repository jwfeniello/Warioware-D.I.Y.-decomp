/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundEditorPanelVisibilityWide_021f7428 ov018_021f7428_usa_m2c
#define SetSoundEditorPanelVisibilityNarrow_021f74d8 ov018_021f74d8_usa_m2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 SetControlVisibility();

void SetSoundEditorPanelVisibilityWide_021f7428(s32 arg0, s32 arg1) {
    s32 var_r7;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r8_3;

    var_r8 = 2;
    do {
        SetControlVisibility((void *) ((var_r8 * 0x170) + (arg0 + 0xE66C)), arg1);
        var_r8 += 1;
    } while (var_r8 < 0xA);
    var_r8_2 = 0xE;
    do {
        SetControlVisibility((void *) ((var_r8_2 * 0x170) + (arg0 + 0xE66C)), arg1);
        var_r8_2 += 1;
    } while (var_r8_2 < 0x16);
    var_r8_3 = 0x1B;
    do {
        SetControlVisibility((void *) ((var_r8_3 * 0x170) + (arg0 + 0xE66C)), arg1);
        var_r8_3 += 1;
    } while (var_r8_3 < 0x23);
    var_r7 = 0x27;
    do {
        SetControlVisibility((void *) ((var_r7 * 0x170) + (arg0 + 0xE66C)), arg1);
        var_r7 += 1;
    } while (var_r7 < 0x2F);
}

void SetSoundEditorPanelVisibilityNarrow_021f74d8(s32 arg0, s32 arg1) {
    s32 var_r7;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r8_3;

    var_r8 = 3;
    do {
        SetControlVisibility((void *) ((var_r8 * 0x170) + (arg0 + 0xE66C)), arg1);
        var_r8 += 1;
    } while (var_r8 < 9);
    var_r8_2 = 0xF;
    do {
        SetControlVisibility((void *) ((var_r8_2 * 0x170) + (arg0 + 0xE66C)), arg1);
        var_r8_2 += 1;
    } while (var_r8_2 < 0x15);
    var_r8_3 = 0x1C;
    do {
        SetControlVisibility((void *) ((var_r8_3 * 0x170) + (arg0 + 0xE66C)), arg1);
        var_r8_3 += 1;
    } while (var_r8_3 < 0x22);
    var_r7 = 0x28;
    do {
        SetControlVisibility((void *) ((var_r7 * 0x170) + (arg0 + 0xE66C)), arg1);
        var_r7 += 1;
    } while (var_r7 < 0x2E);
}

