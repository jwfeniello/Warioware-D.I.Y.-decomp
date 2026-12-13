/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSlotValue3 main_02006248_usa_m2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 GetSlotValue3(s32 arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 3)) {
        return M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0xD5030);
    }
    return 0;
}

