/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeTouchCallbackIfTouching main_0200e208_usa_m2cvirtual
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
#define GetTouchPosition target_020059b4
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

struct MethodTable10 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual M2C_UNK invoke(...);
};
extern "C" M2C_UNK target_020c97d8;
extern "C" s32 GetTouchOffsetX(...);
extern "C" s32 GetTouchOffsetY(...);
extern "C" void * GetTouchPosition(...);

extern "C" s32 InvokeTouchCallbackIfTouching(void **arg0) {
    s32 temp_r4;
    s32 var_r0;

    if (M2C_FIELD(GetTouchPosition(&target_020c97d8), u16 *, 4) != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return 0;
    }
    temp_r4 = GetTouchOffsetX(arg0);
    return ((MethodTable10 *)(arg0))->invoke(temp_r4, GetTouchOffsetY(arg0));
}

