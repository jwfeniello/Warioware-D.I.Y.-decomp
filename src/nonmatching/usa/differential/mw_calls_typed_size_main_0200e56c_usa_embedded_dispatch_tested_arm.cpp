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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern "C" M2C_UNK target_02005ba4(...);
extern "C" M2C_UNK target_0200d3d8(...);
extern "C" M2C_UNK target_0200d75c(...);
extern "C" M2C_UNK target_0200d78c(...);
extern "C" M2C_UNK target_0200d814(...);
extern M2C_UNK target_020c97d8;
extern "C" s32 target_0200e268(...);
extern "C" s32 target_0200e290(...);
extern "C" s32 target_0200f3f0(...);
extern "C" s16 target_0200eed4(...);
extern "C" s16 target_0200eeec(...);
extern "C" s32 target_020059d8(...);
extern "C" s32 target_020059e0(...);
extern "C" s32 target_020059e8(...);
extern "C" s32 target_02005a2c(...);
extern "C" s32 target_0200e7ac(...);
extern "C" s32 target_0200ea68(...);
extern "C" u16 * target_02005950(...);
extern "C" u16 * target_020059b4(...);
extern "C" void target_0200e560(...);


struct MethodTable12 {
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
    virtual void reserved_10();
    virtual void reserved_11();
    virtual M2C_UNK invoke(...);
};
struct MethodTable11 {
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
    virtual void reserved_10();
    virtual M2C_UNK invoke(...);
};
extern "C" s32 main_0200e56c_usa_embedded_dispatch(void *arg0, s32 arg1, s32 arg2) {
    s32 spC;
    s32 temp_r11;
    s32 temp_r4;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r4;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r8;
    s32 var_r8_2;
    u32 var_r0;
    u32 var_r0_3;
    u32 var_r7;

    if (M2C_FIELD(arg0, s32 *, 0x58) == 0) {
        return 0;
    }
    var_r8 = arg1;
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x21) << 0x1C) >> 0x1F) == 0) {
        var_r8_2 = 0;
        M2C_FIELD(arg0, s8 *, 0x1E) = 0;
        var_r7 = 0;
        var_r0 = M2C_FIELD(&target_020c97d8, s32 *, 4) + 1;
        if (var_r0 > 0x78U) {
            var_r0 = 0x78;
        }
loop_10:
        if (var_r7 < (u32) (var_r0 - 1)) {
            if ((var_r8_2 | target_0200e7ac(&target_020c97d8, var_r7)) != 0) {
                var_r8_2 = 1;
            } else {
                var_r8_2 = 0;
            }
            var_r7 += 1;
            goto loop_10;
        }
        var_r5 = 0;
        var_r6 = 0;
        if (M2C_FIELD(target_020059b4(&target_020c97d8), u16 *, 4) != 0) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        if ((var_r0_2 != 0) && (((MethodTable11 *)(arg0))->invoke() != 0)) {
            var_r6 = 1;
        }
        if ((var_r6 != 0) && (arg2 == 0)) {
            var_r5 = 1;
        }
        if (M2C_FIELD(target_020059b4(&target_020c97d8), u16 *, 4) != 0) {
            var_r6_2 = 1;
        } else {
            var_r6_2 = 0;
        }
        temp_r4 = target_020059d8(&target_020c97d8);
        if ((arg1 | target_0200ea68(arg0, var_r6_2, var_r5, temp_r4, target_020059e0(&target_020c97d8), var_r8_2, arg1)) != 0) {
            var_r8 = 1;
        } else {
            var_r8 = 0;
        }
    } else {
        var_r0_3 = M2C_FIELD(&target_020c97d8, s32 *, 4) + 1;
        if (var_r0_3 > 0x78U) {
            var_r0_3 = 0x78;
        }
        var_r5_2 = var_r0_3 - 2;
        if (arg2 == 0) {
            var_r6_3 = 1;
        } else {
            var_r6_3 = 0;
        }
loop_49:
        if (var_r5_2 >= 0) {
            var_r4 = 0;
            M2C_FIELD(arg0, s8 *, 0x1E) = (s8) var_r5_2;
            var_r7_2 = 0;
            if (M2C_FIELD(target_02005950(&target_020c97d8, var_r5_2), u16 *, 4) != 0) {
                var_r0_4 = 1;
            } else {
                var_r0_4 = 0;
            }
            if ((var_r0_4 != 0) && (((MethodTable12 *)(arg0))->invoke(var_r5_2) != 0)) {
                var_r7_2 = 1;
            }
            if ((var_r7_2 != 0) && (var_r6_3 != 0)) {
                var_r4 = 1;
            }
            if (M2C_FIELD(target_02005950(&target_020c97d8, var_r5_2), u16 *, 4) != 0) {
                var_r7_3 = 1;
            } else {
                var_r7_3 = 0;
            }
            spC = target_020059e8(&target_020c97d8, var_r5_2);
            temp_r11 = target_02005a2c(&target_020c97d8, var_r5_2);
            if ((var_r8 | target_0200ea68(arg0, var_r7_3, var_r4, spC, temp_r11, target_0200e7ac(&target_020c97d8, (u32) var_r5_2), arg1)) != 0) {
                var_r8 = 1;
            } else {
                var_r8 = 0;
            }
            var_r5_2 -= 1;
            goto loop_49;
        }
    }
    return var_r8;
}