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
extern s32 target_020c288c;
s32 target_02005c10(void *);
s32 target_02012974(void *);
void * target_01ff81fc(void *);
void target_0203be9c(void *);
void target_020b6c44(void *, s32, s32, void *);

s32 ** main_0203b620_eur_m2c_stackargs_sweep_sp2p4_byte(s32 **arg0) {
    *arg0 = &target_020c288c;
    target_0203be9c(arg0);
    target_02012974(((void *)arg0) + 0xB360);
    target_02012974(((void *)arg0) + 0xB1F0);
    target_02012974(((void *)arg0) + 0xB080);
    target_02012974(((void *)arg0) + 0xAF10);
    target_02012974(((void *)arg0) + 0xADA0);
    target_02012974(((void *)arg0) + 0xAC30);
    target_020b6c44(((void *)arg0) + 0x7870, 0x24, 0x170, target_02012974);
    target_02012974(((void *)arg0) + 0x7700);
    target_020b6c44(((void *)arg0) + 0x68A0, 0xA, 0x170, target_02012974);
    target_020b6c44(((void *)arg0) + 0x6450, 3, 0x170, target_02012974);
    target_020b6c44(((void *)arg0) + 0x6E0, 0x41, 0x170, target_02012974);
    target_02005c10(((void *)arg0) + 0x6D8);
    target_020b6c44(((void *)arg0) + 0x138, 0x24, 0x28, target_01ff81fc);
    target_01ff81fc(((void *)arg0) + 0x110);
    target_01ff81fc(((void *)arg0) + 0xE8);
    target_02011c5c(arg0);
    return arg0;
}

