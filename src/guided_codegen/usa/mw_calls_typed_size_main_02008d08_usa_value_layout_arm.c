/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocateTileBuffer main_02008d08_usa_value_layout
#define AllocWithFlags target_02002730
#define ReleaseTileBuffer target_02008dec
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


u32 * AllocWithFlags();
void ReleaseTileBuffer();

void AllocateTileBuffer(void *arg0, u32 arg1) {
    s32 var_r3;

    ReleaseTileBuffer();
    switch (arg1) {
    case 6:
    default:
        break;
    case 0:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x10U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x10U;
        break;
    case 1:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x20U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x20U;
        break;
    case 2:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x20U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x40U;
        break;
    case 3:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x40U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x20U;
        break;
    case 4:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x40U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x40U;
        break;
    case 5:
        M2C_FIELD(arg0, u16 *, 0xA) = 0x80U;
        M2C_FIELD(arg0, u16 *, 0xC) = 0x80U;
        break;
    }
    if (M2C_FIELD(arg0, u16 *, 0xE) == 1) {
        var_r3 = 1;
    } else {
        var_r3 = 2;
    }
    s32 first=M2C_FIELD(arg0, u16 *, 0xA)*M2C_FIELD(arg0, u16 *, 0xC); s32 area=first*var_r3;
    M2C_FIELD(arg0, s16 *, 8) = (u16) (area);
    M2C_FIELD(arg0, u32 **, 4) = AllocWithFlags((u32) M2C_FIELD(arg0, u16 *, 8), 0);
}
