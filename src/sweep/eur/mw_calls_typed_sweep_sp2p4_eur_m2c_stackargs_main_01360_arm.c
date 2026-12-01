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
extern s32 target_021a0620;
s32 target_02007298(M2C_UNK *, u32, M2C_UNK *, u32);
u32 target_0202df08(s32, u32);
void target_0202ce7c(void *, s32);

void main_0202ced0_eur_m2c_stackargs_sweep_sp2p4_byte(s32 arg0, s32 arg1, u32 *arg2, u32 arg3) {
    s8 temp_r4;

    target_0202ce7c((void *) arg0, arg1);
    temp_r4 = M2C_FIELD((arg0 + arg1), s8 *, 0x18);
    *arg2 = target_0202df08((s32) (((void *)arg2) + 4), arg3);
    target_02007298(&target_021a0620, ((temp_r4 + (arg1 * 2)) << 0x10) + 0x20000, (s32 *) arg2, arg3 + 4);
}

