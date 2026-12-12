/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepCanvasLineFillRow main_02013bf0_usa_branches
#define DrawCanvasLine target_0201321c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 DrawCanvasLine();

s32 StepCanvasLineFillRow(void *arg0) {
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r2_3;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0x30);
    if (temp_r2 <= (s32) M2C_FIELD(arg0, s32 *, 0x38)) {
        temp_r2_2 = temp_r2 + M2C_FIELD(arg0, s32 *, 0x3C);
        DrawCanvasLine((s32) arg0, M2C_FIELD(arg0, s32 *, 0x2C), temp_r2_2, M2C_FIELD(arg0, s32 *, 0x34), temp_r2_2, M2C_FIELD(arg0, s32 *, 0x60));
    } else {
        temp_r2_3 = temp_r2 - M2C_FIELD(arg0, s32 *, 0x3C);
        DrawCanvasLine((s32) arg0, M2C_FIELD(arg0, s32 *, 0x2C), temp_r2_3, M2C_FIELD(arg0, s32 *, 0x34), temp_r2_3, M2C_FIELD(arg0, s32 *, 0x60));
    }
    temp_r1_2 = M2C_FIELD(arg0, s32 *, 0x3C);
    if (temp_r1_2 == M2C_FIELD(arg0, s32 *, 0x44)) {
        return 1;
    }
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (temp_r1_2 + 1);
    return 0;
}

