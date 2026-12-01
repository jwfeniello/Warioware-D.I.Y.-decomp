/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;


u32 ov030_0224b974_usa_m2c_consensus_composed(u32 arg0, s32 *arg1) {
    *arg1 = 0x14;
    switch (arg0) {
    case 0:
        *arg1 = 0;
        return 1U;
    case 1:
        return 2U;
    case 2:
        return 3U;
    case 3:
        return 4U;
    case 4:
        return 5U;
    case 5:
        return 6U;
    case 6:
        *arg1 = 9;
        return 7U;
    case 7:
        return 8U;
    case 8:
        return 9U;
    case 9:
        return 0xAU;
    case 10:
        return 0xBU;
    case 11:
        return 0xCU;
    case 12:
        return 0xDU;
    case 13:
        return 0xEU;
    case 14:
        return 0xFU;
    case 15:
        return 0x10U;
    case 16:
        return 0x11U;
    case 17:
        return 0x12U;
    case 18:
        return 0x13U;
    case 19:
        return 0x14U;
    case 20:
        return 0x15U;
    case 21:
        return 0x1EU;
    case 22:
        return 0x16U;
    default:
        return 0x16U;
    }
}

