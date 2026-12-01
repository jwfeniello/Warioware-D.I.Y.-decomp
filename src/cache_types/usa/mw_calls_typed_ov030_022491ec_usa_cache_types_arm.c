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


M2C_UNK target_0224a734();
extern M2C_UNK target_02256694;
s32 target_0224a708();

M2C_UNK * ov030_022491ec_usa_cache_types(M2C_UNK *arg0) {
    unsigned char *temp_r0;
    s32 temp_r0_2;

    temp_r0_2 = target_0224a708();
    temp_r0 = M2C_FIELD(&target_02256694, M2C_UNK *(**)(s32, M2C_UNK), 0xC)(temp_r0_2 + 1, 4);
    if (temp_r0 != NULL) {
        target_0224a734(temp_r0, arg0, temp_r0_2);
        *(temp_r0 + temp_r0_2) = 0;
    }
    return temp_r0;
}
