/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsArrangementBarEditable ov018_021f7a8c_usa_context
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


extern s32 target_021a2c24;
extern u8 *target_021a2c1c;

s32 IsArrangementBarEditable(s32 arg0, s32 arg1) {
    if (target_021a2c24 == 0) {
        return 1;
    }
    if (target_021a2c24 == 1) {
        return 0;
    }
    if (M2C_FIELD(((arg1 * 0x114) + (s32) target_021a2c1c), u8 *, 0x116) == 0) {
        return 1;
    }
    return 0;
}

