/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsGraphicsToolUnlocked ov017_021ff7f0_usa_recovered_types
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;

s32 IsGraphicsToolUnlocked(s32 arg0, s32 arg1, s32 arg2) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD((M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + arg1), u8 *, 0xB8FC) != 0) {
        return 1;
    }
    if (M2C_FIELD(((u8 *)(M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + (arg1 * 4)) + arg2), u8 *, 0xB90B) != 0) {
        return 1;
    }
    return 0;
}
