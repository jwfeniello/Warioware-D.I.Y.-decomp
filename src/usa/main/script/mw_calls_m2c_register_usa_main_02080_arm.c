/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSlotValue3Alt main_0204f4e0_usa_m2c_register
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

u32 GetSlotValue3Alt(s32 arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 3)) {
        return M2C_FIELD((arg0 + (arg1 * 4)), u32 *, 0x10);
    }
    return 0U;
}

