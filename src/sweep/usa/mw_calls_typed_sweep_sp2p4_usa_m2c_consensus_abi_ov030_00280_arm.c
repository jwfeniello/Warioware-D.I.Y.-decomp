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
extern M2C_UNK target_02252a08;
s32 target_02215b6c(s32, s32);
s32 target_02215c0c(s32, s32, s32);
void target_0221997c(void);

void ov030_02219534_usa_m2c_consensus_abi_sweep_sp2p4_natural(u32 arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r1;

    if ((M2C_FIELD(&target_02252a08, void **, 0xC) != NULL) && (arg0 != 0)) {
        target_02215b6c((s32) arg0, arg1);
        temp_r0 = M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0);
        if ((temp_r0 != 0) && (temp_r0 != 2)) {
            temp_r1 = M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x5C);
            if (temp_r1 != 0) {
                target_02215c0c(4, temp_r1, 0);
                M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x5C) = 0;
            }
            M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), M2C_UNK (**)(u32, u8, s32), 0x2C)(arg0, M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1D), M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x30));
        }
        target_0221997c();
    }
}

