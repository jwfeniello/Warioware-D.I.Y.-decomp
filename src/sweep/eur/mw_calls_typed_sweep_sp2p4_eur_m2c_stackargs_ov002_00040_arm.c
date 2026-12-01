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
extern s32 target_021a38e0;
void target_0200eafc(void *, s32);
void target_02011a3c(void *, s32, s32);
void target_02038700(void *, void *, u8, s32, s32);
void target_021e66dc(void *, s32);
void target_021e718c(void *, s32, u16);
void target_021ebfb0(void *, s32, s32, s32);

void ov002_021e4468_eur_m2c_stackargs_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s32 outgoing_0;

    M2C_FIELD(arg0, u8 *, 0x2DC52) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC52) | 4);
    M2C_FIELD(arg0, u8 *, 0x2DC53) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC53) & ~2);
    target_02011a3c(((void *)arg0) + 0x10104, 0, 0);
    target_0200eafc(((void *)arg0) + 0x4C54, 0);
    target_0200eafc(((void *)arg0) + 0x642C, 0);
    target_021e66dc(arg0, 0);
    target_021e718c(arg0, target_021a38e0 + 5, 0U);
    target_021ebfb0(arg0, 0x2000, 0x1000, 3);
    outgoing_0 = 0;
    target_02038700(arg0, (void *) arg1, 0U, 1, outgoing_0);
}

