/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScrollOffsetFromWidgetY ov025_021efc74_usa_cache_types
#define GetAbsoluteY target_0200eeec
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

struct Data_GetAbsoluteY_arg0 {
    u8 padding_0[22];
    s16 field_16;
    u8 padding_18[34];
    s16 field_3a;
};
s16 GetAbsoluteY(struct Data_GetAbsoluteY_arg0 *);

void UpdateScrollOffsetFromWidgetY(void *arg0) {
    void *var_r0;
    int var_r1;

    if ((s32) GetAbsoluteY(arg0 + 0x42ECC) > 0x68) {
        var_r0 = arg0 + 0x43000;
        var_r1 = 0x40;
    } else {
        var_r1 = GetAbsoluteY(arg0 + 0x42ECC) - 0x28;
        var_r0 = arg0 + 0x43000;
    }
    M2C_FIELD(var_r0, s16 *, 0x52) = var_r1;
}
