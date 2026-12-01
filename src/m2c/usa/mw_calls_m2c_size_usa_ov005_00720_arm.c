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


extern u8 *target_021a2b90;
s32 target_021ff828();
s32 target_021ff850();

s32 ov005_021fffd8_usa_m2c(void *arg0) {
    if (target_021ff850() != 0) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return 1;
    }
    return 0;
}

s32 ov005_021fffb4_usa_m2c(void *arg0) {
    if (target_021ff828() != 0) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return 1;
    }
    return 0;
}

s32 ov005_0220139c_usa_m2c(void *arg0) {
    if ((u32) M2C_FIELD(arg0, u32 *, 0x25B8) >= 3U) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return 0;
    }
    return 1;
}

s32 ov005_02201498_usa_m2c(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(target_021a2b90, s32 *, 0x750);
    if ((temp_r1 != 0) && (temp_r1 != 4)) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return 0;
    }
    return 1;
}

