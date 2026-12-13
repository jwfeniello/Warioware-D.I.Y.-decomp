/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConsumePendingFlag main_02018c2c_usa_m2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 ConsumePendingFlag(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x35) != 0) {
        M2C_FIELD(arg0, u8 *, 0x35) = 0U;
        return 1;
    }
    return 0;
}

