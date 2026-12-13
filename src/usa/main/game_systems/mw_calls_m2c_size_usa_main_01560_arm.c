/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAllObjectsField main_02034460_usa_m2c
#define SetEditorListControlsVisibility main_02034430_usa_m2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetControlVisibility();

void SetAllObjectsField(s32 arg0, s16 arg1) {
    s32 temp_r3;
    s32 var_ip;

    var_ip = 0;
    do {
        temp_r3 = (var_ip * 0x118) + arg0;
        var_ip += 1;
        M2C_FIELD(temp_r3, s16 *, 0xF0) = arg1;
    } while (var_ip < 0xF);
}

void SetEditorListControlsVisibility(s32 arg0, M2C_UNK arg1) {
    s32 var_r6;

    var_r6 = 0;
    do {
        SetControlVisibility((void *) ((var_r6 * 0x118) + (arg0 + 0x18)), arg1);
        var_r6 += 1;
    } while (var_r6 < 0xF);
}

