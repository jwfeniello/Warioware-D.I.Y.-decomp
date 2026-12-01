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
extern "C" s32 target_02005bb0(...);
extern "C" s32 target_020387d4(...);
extern "C" s32 target_021fc004(...);
extern "C" s32 target_02202b54(...);
extern "C" s32 target_02202b90(...);

extern "C" void ov005_021fc050_usa_native_null(void *arg0) {
    s32 var_r5;

    if (M2C_FIELD(arg0, s32 *, 0x2588) != 0) {
        return;
    }
    var_r5 = 0;
    if (target_02202b54(arg0) != 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x2534) < 0x3C) {
            var_r5 = 1;
        } else {
            target_020387d4((s32) arg0);
            target_02005bb0(((u8 *)arg0) + 0x4BB80, 0xF);
        }
    } else if (target_02202b90(arg0) == 0) {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        return;
    }
    target_021fc004(arg0, 0, static_cast<Callback>(0));
}

