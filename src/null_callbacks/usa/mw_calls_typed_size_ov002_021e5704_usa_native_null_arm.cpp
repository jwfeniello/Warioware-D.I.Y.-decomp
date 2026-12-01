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

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" M2C_UNK target_020c94f4;
extern "C" M2C_UNK target_021a0af8;
extern "C" M2C_UNK target_021a0b0c;
extern "C" s32 target_01ff87fc(...);
extern "C" s32 target_02008fac(...);
extern "C" s32 target_021a2bdc;
extern "C" s32 target_021e5650(...);
extern "C" s32 target_021e5b10(...);
extern "C" s32 target_021e7d4c(...);
extern "C" s32 target_021e7f88(...);
extern "C" s32 target_021ea6d4(...);
extern "C" s32 target_021eb1ec(...);

extern "C" void ov002_021e5704_usa_native_null(void *arg0, void *arg1) {
    target_021e5650(arg0, (s32) arg1);
    M2C_FIELD(&target_020c94f4, s32 *, 0xAC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x8C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x90) = 0;
    target_02008fac(&target_021a0af8, 0, &target_021a0b0c);
    target_01ff87fc((void *) ((target_021a2bdc * 0x28) + (s32) (((u8 *)arg0) + 0x2598)), 0x16, 0, 0, 0x4000);
    M2C_FIELD(arg1, Callback *, 0x5C) = 0;
    M2C_FIELD(arg1, Callback *, 0xA4) = 0;
    M2C_FIELD(arg1, Callback *, 0xB4) = 0;
    if (target_021a2bdc != 3) {
        target_021e7d4c(arg0, 0, 1);
    } else {
        target_021e7f88(arg0, 0, 1);
    }
    target_021ea6d4(arg0, (s32) (((u8 *)arg0) + 0x1062C));
    target_021eb1ec((s32) arg0, 1, 0);
    target_021e5b10(arg0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
}

