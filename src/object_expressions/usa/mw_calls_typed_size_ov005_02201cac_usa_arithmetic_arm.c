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


M2C_UNK target_0200e360();
M2C_UNK target_0200ea20();
M2C_UNK target_0200ee2c();
M2C_UNK target_02011960();
s32 target_021ea9f4();

void ov005_02201cac_usa_arithmetic(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r1;
    s32 var_r7;

    var_r7 = 1;
    do {
        temp_r5 = var_r7 * 0x170;
        target_0200ee2c((arg0 + 0x45B4) + temp_r5, arg1);
        if (arg2 != 0) {
            target_0200e360((arg0 + 0x45B4) + temp_r5);
        }
        if (arg1 == 0) {
            target_02011960((arg0 + 0x45B4) + temp_r5, 0, 0);
        }
        var_r7 += 1;
    } while (var_r7 < 3);
    if (target_021ea9f4(arg0) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_0200ea20((s32) (arg0 + 0x4724), var_r1);
    target_0200ea20((s32) (arg0 + 0x4894), target_021ea9f4(arg0));
}

