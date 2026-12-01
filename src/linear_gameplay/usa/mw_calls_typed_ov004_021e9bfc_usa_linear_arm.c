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


extern s32 target_0202c1a4(s32, s32);
extern u8 target_021a2c24[];
extern u8 target_021a2cd4[];
extern u8 target_021a2d24[];
extern u8 target_021b5d24[];
extern u8 target_021cad24[];
extern void target_02002298(u32, u32);

void ov004_021e9bfc_usa_linear(void * arg0) {
    target_0202c1a4(((u32)target_021a2d24), ((u32)target_021b5d24));
    *(u32 *)((((u32)target_021cad24) + 0xb2c)) = ((u32)target_021b5d24);
    u32 value1 = *(u32 *)((((u32)arg0) + 0x10));
    target_02002298(value1, 0xfu);
    *(u8 *)((((u32)target_021a2cd4) + 0x1c)) = 1;
    *(u32 *)(((u32)target_021a2c24)) = 2;
}

