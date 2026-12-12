/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsValidTransferDate ov005_022015f0_usa_context
#define CompareDates target_021de788
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 CompareDates();
extern u8 *target_021a2b90;

s32 IsValidTransferDate(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 == 0x7D0) {
        return 1;
    }
    if (arg1 <= 0x7D0) {
        return 0;
    }
    if (arg2 <= 0) {
        return 0;
    }
    if (arg3 <= 0) {
        return 0;
    }
    if (CompareDates(M2C_FIELD(target_021a2b90, s32 *, 0x754) + 0x7D0, M2C_FIELD(target_021a2b90, s32 *, 0x758), M2C_FIELD(target_021a2b90, s32 *, 0x75C), arg1, arg2, arg3) >= 0) {
        return 1;
    }
    return 0;
}

