/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferRecordActionValue ov005_021f5cd0_usa_recovered_types
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s8 *target_021a2b90;

s32 GetTransferRecordActionValue(void *arg0, s32 arg1) {
    s32 temp_r2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s8 *temp_r3;

    temp_r2 = M2C_FIELD(target_021a2b90, s32 *, 0xF64);
    temp_r3 = target_021a2b90 + 0xF64;
    switch (temp_r2) {
    case 0:
        if (M2C_FIELD(&temp_r3[arg1], u8 *, 0x7CB8) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    case 1:
        if (M2C_FIELD(&temp_r3[arg1], u8 *, 0xE966) != 0) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        return var_r0_2;
    case 2:
        if (M2C_FIELD(((u8 *)((M2C_FIELD(temp_r3, s32 *, 0x30) * 0x30) + (s32) temp_r3) + arg1), u8 *, 0x14BC4) != 0) {
            var_r0_3 = 1;
        } else {
            var_r0_3 = 0;
        }
        return var_r0_3;
    default:
        return 0;
    }
}
