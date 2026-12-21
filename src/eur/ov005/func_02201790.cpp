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
extern "C" M2C_UNK target_02005c50(...);
extern "C" M2C_UNK target_02039300(...);
extern "C" M2C_UNK target_021fd2dc(...);
extern "C" s32 target_02026484(...);
extern "C" s32 target_02026578(...);
extern "C" s32 target_020265a4(...);
extern "C" s32 target_020267e0(...);
extern "C" s32 target_020268bc(...);
extern "C" s32 target_02203e34(...);
extern "C" s32 target_02203e70(...);
extern "C" u8 *target_021a3890;

extern "C" s32 ov005_02201790_eur_native_null(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r5;
    s32 var_r6;

    if (target_02203e70() != 0) {
        return 0;
    }
    temp_r5 = target_02026484();
    var_r6 = target_020265a4();
    if ((var_r6 == 0) && (target_02026578(temp_r5) == 0)) {
        if ((arg1 != 0) && (target_020268bc(temp_r5) != 0)) {
            var_r6 = 1;
        }
        if ((arg2 != 0) && (target_020267e0(temp_r5) != 0)) {
            var_r6 = 1;
        }
        if (*target_021a3890 != 0) {
            var_r6 = 1;
        }
    }
    if (var_r6 != 0) {
        if ((target_02203e34(arg0) != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x2534) >= 0x3C)) {
            target_02039300(arg0);
            target_021fd2dc(arg0, 0, static_cast<Callback>(0));
            target_02005c50(((u8 *)arg0) + 0x4C700, 0xF);
        }
        return 1;
    }
    return 0;
}

