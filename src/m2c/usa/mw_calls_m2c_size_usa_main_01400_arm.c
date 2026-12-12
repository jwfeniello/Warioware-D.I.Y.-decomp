/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetAnimationSlotByte16 main_0202e664_usa_m2c
#define GetAnimationSlotByte15 main_0202e5f0_usa_m2c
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




u8 GetAnimationSlotByte16(s32 arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 4)) {
        return M2C_FIELD(((arg1 * 0x1C) + arg0), u8 *, 0x16);
    }
    return 0U;
}

u8 GetAnimationSlotByte15(s32 arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 4)) {
        return M2C_FIELD(((arg1 * 0x1C) + arg0), u8 *, 0x15);
    }
    return 0U;
}

