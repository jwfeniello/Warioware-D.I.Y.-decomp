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
extern M2C_UNK target_020cad10;
s32 target_020060ec(void *, s32);
s32 target_0203a8e0(void);
void target_02001cf0(void *, s32);
void target_02005c24(void *, s32);
void target_0200ef08(void *, s32);
void target_02034edc(void *);
void target_0203a388(void *);
void target_021fe77c(void *, s32, s32, s32);

void ov019_021f0b10_eur_m2c_stackargs_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x2B734) = 0;
    target_02001cf0(((void *)arg0) + 0x2B730, 0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    target_021fe77c(arg0, 0, 0, 0);
    target_02034edc(((void *)arg0) + 0x5DB80);
    target_0203a388(arg0);
    target_020060ec(&target_020cad10, 0x1E);
    if (target_0203a8e0() != 0) {
        target_02005c24(((void *)arg0) + 0x29E8, 0x168);
    }
    target_0200ef08(((void *)arg0) + 0x31F8, 1);
    target_0200ef08(((void *)arg0) + 0x5308, 0);
    target_0200ef08(((void *)arg0) + 0x5478, 0);
}

