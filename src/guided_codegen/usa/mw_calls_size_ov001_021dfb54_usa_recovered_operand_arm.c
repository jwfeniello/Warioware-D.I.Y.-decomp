/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyMathOpField ov001_021dfb54_usa_recovered_operand
#define MathOp208f764ThenConvert target_0208f6e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c94f4;
s32 MathOp208f764ThenConvert(s32);

void ApplyMathOpField(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;

    M2C_FIELD(arg0, s32 *, 0x448C) = (s32) (M2C_FIELD(arg0, s32 *, 0x448C) + (0x800 - (M2C_FIELD(arg0, s32 *, 0x4494) << 7)));
    temp_r0 = MathOp208f764ThenConvert(M2C_FIELD(arg0, s32 *, 0x448C));
    M2C_FIELD(&target_020c94f4, s32 *, 0x19C) = temp_r0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1A0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1A4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1A8) = temp_r0;
    M2C_FIELD(arg0, s32 *, 0x4490) = (s32) (M2C_FIELD(arg0, s32 *, 0x4490) + (0x800 - (M2C_FIELD(arg0, s32 *, 0x4494) << 7)));
    temp_r0_2 = MathOp208f764ThenConvert(M2C_FIELD(arg0, s32 *, 0x4490));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1BC) = temp_r0_2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1C0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1C4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1C8) = temp_r0_2;
    M2C_FIELD(arg0, s32 *, 0x4494) = (s32) (M2C_FIELD(arg0, s32 *, 0x4494) + 1);
}
