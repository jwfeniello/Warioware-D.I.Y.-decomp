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
extern M2C_UNK target_02252310;
extern M2C_UNK target_022524c0;
extern M2C_UNK target_022524d4;
extern s32 target_022568b0;
s32 target_02215b50();
u32 target_02215a14();
void target_0224b108();

s32 ov030_0224b160_usa_m2c_abi_sweep_sp2p4_natural(u32 *arg0) {
    if (target_02215b50() != 0) {
        target_0224b108(0x422, &target_022524c0, target_02215a14(0));
        if (arg0 != NULL) {
            *arg0 = 0x16;
        }
        return 1;
    }
    switch (M2C_FIELD(&target_022568b0, s32 *, 4)) {
    case 0:
        target_0224b108(0x429, &target_02252310);
        if (arg0 != NULL) {
            *arg0 = 0x13;
        }
        return 1;
    case 2:
        target_0224b108(0x42E, &target_022524d4);
        if (arg0 != NULL) {
            *arg0 = 0x14;
        }
        return 1;
    default:
        return 0;
    }
}

