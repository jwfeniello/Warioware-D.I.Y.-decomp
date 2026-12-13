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
extern s32 target_020c16c8;
s32 target_02019954(s32);
void * target_02018774(void *);
void target_0201a040(void *);
void target_020b6c44(void *, s32, s32, void *);

s32 ** main_02019968_eur_m2c_stackargs_sweep_sp2p4_byte(s32 **arg0) {
    *arg0 = &target_020c16c8;
    target_0201a040(arg0);
    target_020b6c44(((void *)arg0) + 0xF54, 0x10, 0x5C, target_02019954);
    target_020b6c44(((void *)arg0) + 0x994, 0x10, 0x5C, target_02019954);
    target_02018774(((void *)arg0) + 0x944);
    target_02018774(((void *)arg0) + 0x8F4);
    return arg0;
}

