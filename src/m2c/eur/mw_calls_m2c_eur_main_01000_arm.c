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


M2C_UNK target_02020c68();
M2C_UNK target_02022f40();
M2C_UNK target_02022f9c();
M2C_UNK target_02023204();
M2C_UNK target_02024f80();
M2C_UNK target_020250ac();
M2C_UNK target_020962fc();
s32 target_02024ccc();
s32 target_02024e3c();
s32 target_02024e88();
u8 target_02022ee0();

s32 main_02022294_eur_m2c(s32 *arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        target_02020c68(0x8AA);
    }
    temp_r4 = target_02024e3c(arg0, arg1, arg2, arg3);
    target_020250ac(arg0);
    return temp_r4;
}

void main_02021eac_eur_m2c(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x31BC);
    if ((temp_r0 != 0) && (arg1 != 0)) {
        target_020962fc(temp_r0, arg1, 0x40);
    }
}

void main_02022e94_eur_m2c(s32 *arg0, u8 arg1) {
    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        target_02020c68(0xC2F);
    }
    if (target_02022ee0(arg0) == 0) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xF6C) = 1;
    M2C_FIELD(arg0, u8 *, 0xF6D) = arg1;
    target_02022f9c(arg0);
}

u8 main_02022490_eur_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x317C) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x317E) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, s32 *, 0x3180) != 0) {
        return 1U;
    }
    return M2C_FIELD(arg0, u8 *, 0x31F2);
}

s32 main_02022230_eur_m2c(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3, u8 arg4) {
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        target_02020c68(0x882);
    }
    temp_r4 = target_02024ccc(arg0, arg1, arg2, arg3, (s32) arg4);
    target_020250ac(arg0);
    return temp_r4;
}

u8 main_020223c4_eur_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x3149) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x314B) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x314C) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x314D) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x315C) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x315D) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x316C) != 0) {
        return 1U;
    }
    return M2C_FIELD(arg0, u8 *, 0x31E2);
}

void main_02022e18_eur_m2c(s32 *arg0) {
    s32 temp_r0;

    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        target_02020c68(0xC1F);
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x14);
    switch (temp_r0) {
    case 0:
        target_02022f40(arg0);
        return;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 0) == 0) {
            target_02020c68(0xC8C);
        }
        target_02023204(arg0, 2);
        return;
    default:
        target_02020c68(0xC27);
        return;
    }
}

void main_02022334_eur_m2c(s32 *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        target_02020c68(0x8C8);
    }
    target_02024f80(arg0, arg1);
    target_020250ac(arg0);
}

s32 main_020222e8_eur_m2c(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        target_02020c68(0x8B2);
    }
    temp_r4 = target_02024e88(arg0, arg1, arg2);
    target_020250ac(arg0);
    return temp_r4;
}

