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


extern u8 target_020c1478[];
extern void target_0200d75c(u32, u32, u32, u32, u32, u32);
extern void target_0200d814(u32);
extern void target_0200ee98(u32);

void main_02039864_usa_linear_guards(void * arg0) {
    s16 value0;
    u32 value1;
    u32 value2;
    target_0200ee98((((u32)arg0) + 0xe14));
    value0 = *(s16 *)((((u32)arg0) + 0xe2a));
    *(u16 *)((((u32)arg0) + 0xe28)) = 2;
    *(u16 *)((((u32)arg0) + 0xe2a)) = 0;
    if (((u32)(((((0x20u - value0) + ((0x20u - value0) >> 0x1fu)) << 0xfu) >> 0x10u)) < (u32)(1))) {
    }
    *(u16 *)((((u32)arg0) + 0xe4e)) = value0;
    target_0200d814((((u32)arg0) + 0xe38));
    target_0200d75c((((u32)arg0) + 0xe38), 0, 0xffffffffu, 0, value0, 1);
    target_0200d75c((((u32)arg0) + 0xe38), (((u32)(((((0x20u - value0) + ((0x20u - value0) >> 0x1fu)) << 0xfu) >> 0x10u)) < (u32)(1)) ? 1 : ((((0x20u - value0) + ((0x20u - value0) >> 0x1fu)) << 0xfu) >> 0x10u)), 0xffffffffu, 0, 0x20u, 0);
    value1 = *(u32 *)((((u32)target_020c1478) + 0xb0));
    value2 = *(u32 *)((((u32)target_020c1478) + 0xb4));
    *(u32 *)((((u32)arg0) + 0xec8)) = value1;
    *(u32 *)((((u32)arg0) + 0xecc)) = (value2 - 0x70);
    return;
}

