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
extern u64 target_020b3f68_pair();
s32 target_020b3f68(s32, s32);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02037cf8(void *, void *, s32, s32);
void target_021e98b0(s32 *, s32, s32);
void target_021f0d50(void *, s32);

void ov017_021ea8ec_usa_m2c_consensus_abi_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s32 temp_r6;

    M2C_FIELD(arg0, s32 *, 0x1DE38) = (s32) (M2C_FIELD(arg0, s32 *, 0x1DE38) + 1);
    target_021e98b0(((void *)arg0) + 0x1DE38, 0, 2);
    target_021f0d50(arg0, 0x38);
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x1DE38);
    target_02037bd4(arg0, (void *) arg1, 0U, (SECOND_REG(target_020b3f68_pair(temp_r6 + 2, 3)) * 2) + 1, temp_r6);
    target_02037cf8(arg0, (void *) arg1, M2C_FIELD(arg0, s32 *, 0x1DE38), 0);
}

