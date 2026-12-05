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


extern u32 target_02093140(u32, u32, u32, u32, u32, u32);
extern u32 target_02093778(u32);
extern u8 target_020937a0[];
extern u8 target_021d465c[];
extern u8 target_021d4680[];
extern u8 target_021d4684[];
extern u8 target_021d4690[];
extern u8 target_021d4750[];
extern u8 target_021d48d8[];
extern u8 target_027e0000[];

void main_02092fe8_usa_linear_guards(void) {
    u32 value0;
    u32 value1;
    value0 = *(u32 *)((((u32)target_021d465c) + 0xc));
    if (((u32)(value0) != (u32)(0))) {
        return;
    }
    *(u32 *)((((u32)target_021d465c) + 0xc)) = 1;
    *(u32 *)((((u32)target_021d465c) + 0x8)) = ((u32)target_021d4684);
    *(u32 *)((((u32)target_021d465c) + 0x164)) = 0x10u;
    *(u32 *)((((u32)target_021d465c) + 0x160)) = 0;
    *(u32 *)((((u32)target_021d465c) + 0x158)) = 1;
    *(u32 *)((((u32)target_021d465c) + 0x15c)) = 0;
    *(u32 *)((((u32)target_021d465c) + 0x168)) = 0;
    *(u32 *)((((u32)target_021d465c) + 0x2c)) = ((u32)target_021d4750);
    *(u32 *)((((u32)target_021d465c) + 0x28)) = ((u32)target_021d4750);
    if (((s32)(0) <= (s32)(0))) {
    }
    if (((s32)(0) > (s32)(0))) {
    }
    *(u32 *)((((u32)target_021d465c) + 0x188)) = (((u32)target_027e0000) + 0x3780);
    *(u32 *)((((u32)target_021d465c) + 0x184)) = (((s32)(0) > (s32)(0)) ? (((u32)target_027e0000) + 0x3780) : (((s32)(0) <= (s32)(0)) ? 0x27e0080u : ((u32)target_021d465c)));
    *(u32 *)((((u32)target_021d465c) + 0x18c)) = 0;
    *(u32 *)((((u32)target_027e0000) + 0x377c)) = 0xfddb597du;
    value1 = *(u32 *)((((u32)target_021d465c) + 0x184));
    *(u32 *)(value1) = 0x7bf9dd5bu;
    *(u32 *)((((u32)target_021d465c) + 0x194)) = 0;
    *(u32 *)((((u32)target_021d465c) + 0x190)) = 0;
    *(u16 *)((((u32)target_021d465c) + 0x24)) = 0;
    *(u16 *)((((u32)target_021d465c) + 0x26)) = 0;
    *(u32 *)(0x27fffa0u) = ((u32)target_021d4680);
    target_02093778(0);
    target_02093140(((u32)target_021d4690), ((u32)target_020937a0), 0, ((u32)target_021d48d8), 0xc8u, 0x1fu);
    *(u32 *)((((u32)target_021d465c) + 0xa4)) = 0x20u;
    *(u32 *)((((u32)target_021d465c) + 0x98)) = 1;
    return;
}

