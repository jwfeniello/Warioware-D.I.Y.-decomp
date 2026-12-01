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
extern M2C_UNK target_021d4680;
s32 target_02082980(void *);

s32 main_0207e8f0_usa_m2c_consensus_abi_sweep_sp2p4_natural(void) {
    s32 temp_r1;
    u8 temp_r0_2;
    void *temp_r0;

    temp_r0 = M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), void **, 0xA4);
    if (temp_r0 != NULL) {
        if (M2C_FIELD(temp_r0, u8 *, 9) != 0) {
            return target_02082980(temp_r0);
        }
        temp_r1 = M2C_FIELD(temp_r0, s32 *, 0x44);
        if ((temp_r1 != 0) || (temp_r0_2 = M2C_FIELD(temp_r0, u8 *, 8), (temp_r0_2 == 4)) || ((u32) (u8) (temp_r0_2 + 0xF6) <= 1U)) {
            return temp_r1;
        }
        return -1;
    }
    return 0;
}

