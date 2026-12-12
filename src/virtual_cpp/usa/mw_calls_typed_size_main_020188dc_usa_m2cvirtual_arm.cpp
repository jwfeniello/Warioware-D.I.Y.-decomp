/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSendSlotComplete main_020188dc_usa_m2cvirtual
#define ClampChannelLength target_02018934
/* NAMES END */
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

struct MethodTable4 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual M2C_UNK invoke(...);
};
extern "C" void ClampChannelLength(void *, u32);

extern "C" s32 IsSendSlotComplete(void *arg0, s32 arg1, u8 arg2) {
    if (M2C_FIELD(arg0, u8 *, 0x20) != 0) {
        return 1;
    }
    if (arg2 != 0) {
        ClampChannelLength(arg0, (u32) arg1);
        return 0;
    }
    if ((((MethodTable4 *)(arg0))->invoke() == 0) && (arg1 == (M2C_FIELD(arg0, s32 *, 0x14) - 1))) {
        return 1;
    }
    return 0;
}

