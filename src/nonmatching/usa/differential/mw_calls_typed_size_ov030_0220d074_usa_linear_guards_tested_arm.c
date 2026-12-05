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


extern void target_02095540(u32, u32, u32);

void ov030_0220d074_usa_linear_guards(s32 arg0, void * arg1, u8 arg2, void * arg3) {
    u16 value0;
    u8 value1;
    u8 value2;
    value0 = *(u16 *)((((u32)arg1) + 0x2));
    if (((u32)((value0 & 2)) == (u32)(0))) {
    }
    value1 = *(u8 *)((((((u32)arg3) + 0x444) + (arg0 << 2)) + 0x2));
    if (((u32)((((((u32)((value0 & 2)) == (u32)(0)) ? (((s32)(value0) >> 2) + 0x19) : ((s32)(value0) >> 2)) & 0xffu) & 0xffu)) > (u32)(value1))) {
        *(u8 *)((((((u32)arg3) + 0x444) + (arg0 << 2)) + 0x2)) = (((((u32)((value0 & 2)) == (u32)(0)) ? (((s32)(value0) >> 2) + 0x19) : ((s32)(value0) >> 2)) & 0xffu) & 0xffu);
        *(u8 *)((((((u32)arg3) + 0x444) + (arg0 << 2)) + 0x3)) = (((*(u8 *)((((((u32)arg3) + 0x444) + (arg0 << 2)) + 0x3))) & ~ 0x7fu) | (arg2 & 0x7fu));
    }
    target_02095540(((u32)arg1), ((((u32)arg3) + 0x470) + (arg0 * 0xc0u)), 0xc0u);
    return;
}

