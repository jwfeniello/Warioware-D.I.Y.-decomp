/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsUnlockRowComplete main_02029620_usa_hybrid
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 IsUnlockRowComplete(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r1;
    u8 temp_r0;

    for (var_r1 = 0; var_r1 < 0x12; var_r1 += 1) {
    temp_r0 = M2C_FIELD(((arg2 * 0x12) + ((arg1 * 0x5F) + arg0) + var_r1), u8 *, 0x950);
    if (temp_r0 == 0) {
        return 0;
    }
    if (temp_r0 == 3) {
        return 0;
    }
    }
    return 1;
}

