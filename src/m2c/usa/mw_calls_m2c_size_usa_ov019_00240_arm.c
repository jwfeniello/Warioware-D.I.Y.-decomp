/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearEditorControlsDirtyFlag ov019_022036c0_usa_m2c
#define ShowEditorModeButtons ov019_02203680_usa_m2c
#define DrawSelectedObjectName_021f16f0 target_021f16f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DrawSelectedObjectName_021f16f0();

void ClearEditorControlsDirtyFlag(s32 arg0) {
    s32 temp_r3;
    s32 var_ip;
    u8 temp_r1;

    var_ip = 0;
    do {
        temp_r3 = (var_ip * 0x170) + (arg0 + 0x6F70);
        temp_r1 = M2C_FIELD(temp_r3, u8 *, 0x2C);
        var_ip += 1;
        M2C_FIELD(temp_r3, s8 *, 0x2C) = (s8) (temp_r1 & ~1);
    } while (var_ip < 2);
}

void ShowEditorModeButtons(s32 arg0) {
    s32 temp_r3;
    s32 var_ip;
    u8 temp_r1;

    DrawSelectedObjectName_021f16f0();
    var_ip = 0;
    do {
        temp_r3 = (var_ip * 0x170) + (arg0 + 0x6F70);
        temp_r1 = M2C_FIELD(temp_r3, u8 *, 0x2C);
        var_ip += 1;
        M2C_FIELD(temp_r3, s8 *, 0x2C) = (s8) ((temp_r1 & ~1) | 1);
    } while (var_ip < 2);
}

