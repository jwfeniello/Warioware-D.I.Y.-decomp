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


extern s32 target_021a2760;
extern s32 target_021a2bac;
extern s32 target_021a2c48;
extern s32 target_021a2c50;
s8 * target_0200c3cc(M2C_UNK *, s32);
void target_02039814(void *, s32);
void target_021dee6c(void *, void *);
void target_021def24(void *);
void target_021e6f48(void *, s32);
void target_021ea214(void *);

void ov018_021e71a4_usa_affine(void *arg0) {
    s32 var_r0;

    M2C_FIELD(((u8 *)(((target_021a2bac * 0x114) + target_021a2c50)) + (s32)(target_021a2c48)), s8 *, 0x111) = (s8) M2C_FIELD(arg0, s32 *, 0x2B76C);
    target_021ea214(arg0);
    target_021dee6c(arg0 + 0x234B4, arg0 + 0x359C);
    if (target_021a2c48 == 4) {
        target_021def24(arg0 + 0x234B4);
    }
    if (target_021a2c48 == 4) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    target_02039814(arg0, (s32) target_0200c3cc(&target_021a2760, var_r0 + 0x130040));
    target_021e6f48(arg0, 0);
}

