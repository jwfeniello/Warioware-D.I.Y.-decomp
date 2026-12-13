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
extern M2C_UNK target_0224c974;
s32 target_020962fc(void *, void *, s32);
s32 target_0220f8a8(void *);
s32 target_0220f8fc(u8);
u8 target_0220d86c(u32);

void ov054_0220f7e8_eur_m2c_stackargs_sweep_sp2p4_byte(void *arg0, void *arg1, void *arg2) {
    u8 temp_r0;
    void *temp_r5;

    target_020962fc(&target_0224c974, arg2, 0x58);
    M2C_FIELD(arg2, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(arg2, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 4);
    temp_r0 = M2C_FIELD(arg1, u8 *, 0xD0D);
    if ((u32) temp_r0 >= 6U) {
        return;
    }
    temp_r5 = arg1 + (target_0220d86c((u32) temp_r0) << 8);
    if (M2C_FIELD(temp_r5, u8 *, 0xC0) != 0) {
        M2C_FIELD(arg2, s32 *, 0xC) = 0;
        M2C_FIELD(arg2, s32 *, 0x10) = target_0220f8a8(((void *)temp_r5) + 0xC0);
        M2C_FIELD(arg2, s32 *, 0x14) = target_0220f8fc(M2C_FIELD(temp_r5, u8 *, 0xD0));
        M2C_FIELD(arg2, s32 *, 0x18) = target_0220f8a8(((void *)temp_r5) + 0xC4);
        M2C_FIELD(arg2, s32 *, 0x1C) = target_0220f8a8(((void *)temp_r5) + 0xC8);
        M2C_FIELD(arg2, s32 *, 0x20) = target_0220f8a8(((void *)temp_r5) + 0xCC);
        return;
    }
    M2C_FIELD(arg2, s32 *, 0xC) = 1;
    M2C_FIELD(arg2, s32 *, 0x10) = 0;
    M2C_FIELD(arg2, s32 *, 0x14) = 0;
    M2C_FIELD(arg2, s32 *, 0x18) = 0;
    M2C_FIELD(arg2, s32 *, 0x1C) = 0;
    M2C_FIELD(arg2, s32 *, 0x20) = 0;
}

