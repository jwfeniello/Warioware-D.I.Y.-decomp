/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackByteIntoHalfword main_0201a6dc_usa_semantic_lines
#define ByteSwap16 target_02019234_a2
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


u16  ByteSwap16(u16, s32);

void PackByteIntoHalfword(u16 *arg0, u16 *arg1, s32 arg2) {
    s32 temp_r1;
    s32 temp_r1_2;
    s32 var_r0;

    temp_r1 = *arg1;
    if (arg2 != 0) {
        temp_r1_2 = temp_r1 & ~0xFF;
        *arg1 = temp_r1_2;
        u32 call_value_9_0 = (u32)((u16) (*arg0 << 8));
        var_r0 = *arg1 | ByteSwap16(call_value_9_0, (s32) temp_r1_2);
    } else {
        *arg1 = temp_r1 & ~0xFF00;
        var_r0 = *arg1 | (u16) (*arg0 << 8);
    }
    *arg1 = var_r0;
}

