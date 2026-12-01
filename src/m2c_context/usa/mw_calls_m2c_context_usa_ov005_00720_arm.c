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


 target_020263b8();
extern s32 target_020264ac();
extern s32 target_02026714();
extern s32 target_020267f0();
extern s32 target_021de788();
extern s32 target_021ff998();
extern u8 *target_021a2b90;

s32 ov005_021fff88_usa_context(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x28E81) == 0) {
        return 0;
    }
    if (target_021ff998(arg0) >= 0) {
        return 1;
    }
    return 0;
}

s32 ov005_02200448_usa_context(void *arg0, s32 arg1, s32 arg2) {
    void **temp_r0;

    temp_r0 = (void **) target_020263b8();
    if (target_020264ac(temp_r0) != 0) {
        return 1;
    }
    if ((arg1 != 0) && (target_020267f0((s32) temp_r0) != 0)) {
        return 1;
    }
    if ((arg2 != 0) && (target_02026714(temp_r0) != 0)) {
        return 1;
    }
    return 0;
}

s32 ov005_02201504_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (target_021de788(arg1, arg2, arg3, M2C_FIELD(target_021a2b90, s32 *, 0x754) + 0x7D0, M2C_FIELD(target_021a2b90, s32 *, 0x758), M2C_FIELD(target_021a2b90, s32 *, 0x75C)) >= 0) {
        return 1;
    }
    return 0;
}

