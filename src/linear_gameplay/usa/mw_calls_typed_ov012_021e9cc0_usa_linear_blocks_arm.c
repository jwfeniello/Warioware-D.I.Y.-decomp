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


extern s32 target_02031560(s32, s32);
extern s32 target_02031570(s32, s32);
extern s32 target_02031580(s32, s32);
extern s32 target_0208e9f8(void *, s32, s32, s32, s32, s32);
extern u8 target_021cb850[];
extern u8 target_021ea1c8[];
extern u8 target_021ea1d0[];
extern void target_0208c368(void *, s32);
extern void target_0208c3d0(void *, s32, s8);

void ov012_021e9cc0_usa_linear_blocks(s32 arg0, s32 arg1, s32 arg2) {
    u32 value0 = *(u32 *)(((u32)target_021cb850));
    s32 result1 = target_02031580(value0, 4);
    target_0208e9f8((void *)((arg0 + 0x288c)), arg1, 0xffffffffu, 0xffffffffu, 6, ((result1 * 0xeu) + arg2));
    u32 value3 = *(u32 *)(((u32)target_021cb850));
    s32 result4 = target_02031560(value3, 4);
    u8 value5 = *(u8 *)((((u32)target_021ea1d0) + result4));
    target_0208c368((void *)((arg0 + 0x288c)), value5);
    u32 value6 = *(u32 *)(((u32)target_021cb850));
    s32 result7 = target_02031570(value6, 4);
    s8 value8 = *(s8 *)((((u32)target_021ea1c8) + result7));
    target_0208c3d0((void *)((arg0 + 0x288c)), 0xffffu, (s8)(value8));
}

