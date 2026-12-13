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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ca1f4;
extern M2C_UNK target_021a17e4;
extern M2C_UNK target_021a1834;
extern M2C_UNK target_021f11f8;
extern M2C_UNK target_021f1258;
void target_02008ac8(s32, u32 *, s32, s32);
void target_0200904c(void *, s32, void *);

void ov039_021ed174_eur_m2c_stackargs_tables_sweep_sp2p4_array5(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    if (temp_r4 < 8) {
        target_02008ac8(0x15, *(u32 *)((u8 *)&target_021f11f8 + ((temp_r4 * 4))), 0, 1);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0 == 0) || (temp_r4 >= 2)) {
            target_0200904c(&target_021a17e4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
        } else {
            switch (temp_r0) {
            case 0:
                target_0200904c(&target_021a17e4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
                break;
            case 1:
                target_0200904c(&target_021a17e4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BB0)));
                break;
            default:
                target_0200904c(&target_021a17e4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42C78)));
                break;
            }
        }
    } else {
        M2C_FIELD(&target_020ca1f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020ca1f4, s32 *, 0x10) & ~2);
    }
    if (temp_r4 < 9) {
        target_02008ac8(0x25, *(u32 *)((u8 *)&target_021f1258 + ((temp_r4 * 4))), 0, 1);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0_2 == 0) || (temp_r4 >= 8)) {
            target_0200904c(&target_021a1834, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
        } else {
            switch (temp_r0_2) {
            case 0:
                target_0200904c(&target_021a1834, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
                break;
            case 1:
                target_0200904c(&target_021a1834, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BD8)));
                break;
            default:
                target_0200904c(&target_021a1834, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42CA0)));
                break;
            }
        }
    } else {
        M2C_FIELD(&target_020ca1f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020ca1f4, s32 *, 0x138) & ~2);
    }
    M2C_FIELD(&target_020ca1f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020ca1f4, s32 *, 0x10) & ~4);
    M2C_FIELD(&target_020ca1f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020ca1f4, s32 *, 0x138) & ~4);
}

void ov039_021ed410_eur_m2c_stackargs_tables_sweep_sp2p4_array5(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;

    temp_r4 = 0xA - (arg1 >> 0xC);
    if (temp_r4 < 8) {
        target_02008ac8(0x15, *(u32 *)((u8 *)&target_021f11f8 + ((temp_r4 * 4))), 0, 1);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0 == 0) || (temp_r4 >= 2)) {
            target_0200904c(&target_021a17e4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
        } else {
            switch (temp_r0) {
            case 0:
                target_0200904c(&target_021a17e4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42A5C)));
                break;
            case 1:
                target_0200904c(&target_021a17e4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BB0)));
                break;
            default:
                target_0200904c(&target_021a17e4, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42C78)));
                break;
            }
        }
        M2C_FIELD(&target_020ca1f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020ca1f4, s32 *, 0x10) | 2);
    } else {
        M2C_FIELD(&target_020ca1f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020ca1f4, s32 *, 0x10) & ~2);
    }
    if (temp_r4 < 9) {
        target_02008ac8(0x25, *(u32 *)((u8 *)&target_021f1258 + ((temp_r4 * 4))), 0, 1);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4475C);
        if ((temp_r0_2 == 0) || (temp_r4 >= 8)) {
            target_0200904c(&target_021a1834, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
        } else {
            switch (temp_r0_2) {
            case 0:
                target_0200904c(&target_021a1834, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42AFC)));
                break;
            case 1:
                target_0200904c(&target_021a1834, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42BD8)));
                break;
            default:
                target_0200904c(&target_021a1834, 0, (void *) ((temp_r4 * 0x14) + (s32) (arg0 + 0x42CA0)));
                break;
            }
        }
        M2C_FIELD(&target_020ca1f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020ca1f4, s32 *, 0x138) | 2);
        return;
    }
    M2C_FIELD(&target_020ca1f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020ca1f4, s32 *, 0x138) & ~2);
}

