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


extern s32 target_0219f920;
s32 target_0202c4b0(void *, s32);
void  target_0202c600_a5(void *, u8, s32, s32, s32);
void target_02007580(void *);
void target_0202c4e0(void *, u8);

void main_0202c288_usa_narrow_args(s32 *arg0, s32 arg1, s32 arg2) {
    extern void target_0202c600_a2662840387(void *, s32, s32, s32, s32);
    extern void target_0202c4e0_a3197533978(void *, s32);
    s32 outgoing_0;

    if (target_0202c4b0(arg0, arg1) != 0) {
        target_0202c4e0_a3197533978(arg0, arg1);
        target_02007580(&target_0219f920);
        outgoing_0 = 0;
        target_0202c600_a2662840387(arg0, arg1, arg2, 0, outgoing_0);
        target_02007580(&target_0219f920);
    }
}

