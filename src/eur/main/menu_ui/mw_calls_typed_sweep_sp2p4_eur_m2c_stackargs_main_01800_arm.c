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
M2C_UNK ** target_02011c5c(M2C_UNK **);
M2C_UNK ** target_020129e4(M2C_UNK **);
extern s32 target_020c2a80;
s32 target_02005c10(void *);
s32 target_02012974(void *);
void * target_0203e2c8(void *);
void target_0203e83c(void *);
void target_020b6c44(void *, s32, s32, void *);

s32 ** main_0203e2f0_eur_m2c_stackargs_sweep_sp2p4_byte(s32 **arg0) {
    *arg0 = &target_020c2a80;
    target_0203e83c(arg0);
    target_02005c10(((void *)arg0) + 0x99B8);
    target_02012974(((void *)arg0) + 0x9814);
    target_02012974(((void *)arg0) + 0x96A4);
    target_02012974(((void *)arg0) + 0x9534);
    target_020b6c44(((void *)arg0) + 0x89B4, 8, 0x170, target_02012974);
    target_020129e4(((void *)arg0) + 0x88DC);
    target_020129e4(((void *)arg0) + 0x8804);
    target_02012974(((void *)arg0) + 0x8694);
    target_02012974(((void *)arg0) + 0x8524);
    target_020b6c44(((void *)arg0) + 0xE8, 0x5B, 0x174, target_0203e2c8);
    target_02011c5c(arg0);
    return arg0;
}

