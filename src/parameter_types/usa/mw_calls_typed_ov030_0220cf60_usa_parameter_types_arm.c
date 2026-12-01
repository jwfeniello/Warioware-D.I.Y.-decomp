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

struct Data_func_ov030_0220cf60_arg3 {
    u8 padding_0[3346];
    u8 field_d12;
};
struct Data_func_ov030_0220d028_arg3 {
    u8 padding_0[1133];
    u8 field_46d;
    u8 field_46e;
    u8 field_46f;
};
struct Data_func_ov030_0220d028_arg1 {
    u8 padding_0[2];
    u16 field_2;
};
struct Data_func_ov030_0220d074_arg1 {
    u8 padding_0[2];
    u16 field_2;
};
void target_0220d028(u8, struct Data_func_ov030_0220d028_arg1 *, u8, struct Data_func_ov030_0220d028_arg3 *);
void target_0220d074(s32, struct Data_func_ov030_0220d074_arg1 *, u8, void *);

s32 ov030_0220cf60_usa_parameter_types(int arg0, s32 *arg1, u8 arg2, struct Data_func_ov030_0220cf60_arg3 *arg3) {
    s32 var_r3;
    s32 var_r4;
    u8 *var_ip;
    u8 temp_r0;
    u8 temp_r5;

    temp_r5 = arg3->field_d12;
    var_r4 = -1;
    var_r3 = 0;
    if ((s32) temp_r5 > 0) {
        var_ip = &arg3->padding_0[0x74] + 0x400;
loop_2:
        if ((M2C_FIELD(arg1, u8 *, 4) == M2C_FIELD(var_ip, u8 *, 0)) && (M2C_FIELD(arg1, u8 *, 5) == M2C_FIELD(var_ip, u8 *, 1)) && (M2C_FIELD(arg1, u8 *, 6) == M2C_FIELD(var_ip, u8 *, 2)) && (M2C_FIELD(arg1, u8 *, 7) == M2C_FIELD(var_ip, u8 *, 3)) && (M2C_FIELD(arg1, u8 *, 8) == M2C_FIELD(var_ip, u8 *, 4)) && (M2C_FIELD(arg1, u8 *, 9) == M2C_FIELD(var_ip, u8 *, 5))) {
            var_r4 = var_r3;
        } else {
            var_r3 += 1;
            var_ip += 0xC0;
            if (var_r3 < (s32) temp_r5) {
                goto loop_2;
            }
        }
    }
    if (var_r4 == -1) {
        target_0220d028(arg0, (struct Data_func_ov030_0220d028_arg1 *) arg1, arg2, (struct Data_func_ov030_0220d028_arg3 *) arg3);
        temp_r0 = arg3->field_d12;
        var_r4 = 0xA;
        if ((u32) temp_r0 < 0xAU) {
            arg3->field_d12 = temp_r0 + 1;
        }
    } else {
        target_0220d074(var_r4, (struct Data_func_ov030_0220d074_arg1 *) arg1, arg2, arg3);
    }
    return var_r4;
}

