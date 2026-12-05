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

struct Data_func_020a7c68_arg0 {
    u8 padding_0[24];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u8 padding_30[4];
    u32 field_34;
};
struct Data_func_020a7d24_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[4];
    u32 field_24;
};
s32 target_020a7d24(struct Data_func_020a7d24_arg0 *, u32 *);
s32 target_020ad0b8(M2C_UNK *, s32);
s32 target_020b4174(s32, s32);
u8 * target_020a8cf0(s32, u8, s32);
void target_020a7c68(struct Data_func_020a7c68_arg0 *);
void target_020a8c44(u8 *, s8 *, s32);

s32 main_020a8200_usa_stack_v0(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3) {
    union { u32 value; u8 bytes[8]; } sp4;
    s32 sp0;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 var_r6;
    s32 var_r8;
    s32 var_z;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_4;
    u32 temp_r7;
    u32 var_r5;
    u8 *temp_r0_3;
    u8 *temp_r2;
    u8 *temp_r4;
    u8 *var_r10;
    u8 *var_r7;

    var_r10 = arg0;
    sp0 = arg1;
    if (target_020ad0b8(arg3, 0) == 0) {
        target_020ad0b8(arg3, -1);
    }
    var_r5 = sp0 * arg2;
    if ((var_r5 == 0) || (M2C_FIELD(arg3, u8 *, 0xD) != 0) || (temp_r1 = M2C_FIELD(arg3, s32 *, 4), (((u32) (temp_r1 << 0x16) >> 0x1D) == 0))) {
        return 0;
    }
    temp_r0 = (u32) (temp_r1 << 0x13) >> 0x1F;
    var_z = temp_r0 == 0;
    if (temp_r0 != 0) {
        temp_r0_2 = (u32) (temp_r1 << 0x19) >> 0x1E;
        var_z = temp_r0_2 == 2;
        if (temp_r0_2 != 2) {
            var_z = temp_r0_2 == 1;
        }
    }
    temp_r1_2 = M2C_FIELD(arg3, s32 *, 8);
    var_r8 = 1;
    if (!var_z) {
        var_r8 = 0;
    }
    if ((((u32) (temp_r1_2 << 0x1D) >> 0x1D) == 0) && (((u32) (M2C_FIELD(arg3, s32 *, 4) << 0x1B) >> 0x1D) & 2)) {
        M2C_FIELD(arg3, s32 *, 8) = (s32) ((temp_r1_2 & ~7) | 1);
        target_020a7c68((struct Data_func_020a7c68_arg0 *) arg3);
    }
    if (((u32) (M2C_FIELD(arg3, s32 *, 8) << 0x1D) >> 0x1D) != 1) {
        M2C_FIELD(arg3, u8 *, 0xD) = 1U;
        M2C_FIELD(arg3, u32 *, 0x28) = 0U;
        return 0;
    }
    var_r6 = 0;
    if (var_r5 != 0) {
        temp_r0_3 = M2C_FIELD(arg3, u8 **, 0x1C);
        temp_r2 = M2C_FIELD(arg3, u8 **, 0x24);
        if ((temp_r2 == temp_r0_3) && (var_r8 == 0)) {

        } else {
            M2C_FIELD(arg3, u32 *, 0x28) = (u32) (M2C_FIELD(arg3, u32 *, 0x20) - (temp_r2 - temp_r0_3));
loop_21:
            temp_r0_4 = M2C_FIELD(arg3, u32 *, 0x28);
            var_r7 = NULL;
            sp4.value = temp_r0_4;
            if (temp_r0_4 > var_r5) {
                sp4.value = var_r5;
            }
            if ((((u32) (M2C_FIELD(arg3, s32 *, 4) << 0x19) >> 0x1E) == 1) && (sp4.value != 0)) {
                var_r7 = target_020a8cf0((s32) var_r10, 0xAU, (s32) sp4.value);
                if (var_r7 != NULL) {
                    sp4.value = (var_r7 + 1) - var_r10;
                }
            }
            if (sp4.value != 0) {
                target_020a8c44(M2C_FIELD(arg3, u8 **, 0x24), (s8 *) var_r10, (s32) sp4.value);
                var_r10 = &var_r10[sp4.value];
                M2C_FIELD(arg3, u8 **, 0x24) = &M2C_FIELD(arg3, u8 **, 0x24)[sp4.value];
                var_r5 -= sp4.value;
                M2C_FIELD(arg3, u32 *, 0x28) = (u32) (M2C_FIELD(arg3, u32 *, 0x28) - sp4.value);
            }
            if (((M2C_FIELD(arg3, u32 *, 0x28) == 0) || (var_r7 != NULL) || (((u32) (M2C_FIELD(arg3, s32 *, 4) << 0x19) >> 0x1E) == 0)) && (target_020a7d24((struct Data_func_020a7d24_arg0 *) arg3, NULL) != 0)) {
                M2C_FIELD(arg3, u8 *, 0xD) = 1U;
                var_r5 = 0;
                M2C_FIELD(arg3, u32 *, 0x28) = 0U;
            } else {
                var_r6 += sp4.value;
                if ((var_r5 != 0) && (var_r8 != 0)) {
                    goto loop_21;
                }
            }
        }
    }
    if ((var_r5 != 0) && (var_r8 == 0)) {
        temp_r4 = M2C_FIELD(arg3, u8 **, 0x1C);
        temp_r7 = M2C_FIELD(arg3, u32 *, 0x20);
        M2C_FIELD(arg3, u8 **, 0x1C) = var_r10;
        M2C_FIELD(arg3, u32 *, 0x20) = var_r5;
        M2C_FIELD(arg3, u8 **, 0x24) = &var_r10[var_r5];
        if (target_020a7d24((struct Data_func_020a7d24_arg0 *) arg3, &sp4.value) == 0) {
            var_r6 += sp4.value;
        } else {
            M2C_FIELD(arg3, u8 *, 0xD) = 1U;
            M2C_FIELD(arg3, u32 *, 0x28) = 0U;
        }
        M2C_FIELD(arg3, u8 **, 0x1C) = temp_r4;
        M2C_FIELD(arg3, u32 *, 0x20) = temp_r7;
        target_020a7c68((struct Data_func_020a7c68_arg0 *) arg3);
        M2C_FIELD(arg3, u32 *, 0x28) = 0U;
    }
    if (((u32) (M2C_FIELD(arg3, s32 *, 4) << 0x19) >> 0x1E) != 2) {
        M2C_FIELD(arg3, u32 *, 0x28) = 0U;
    }
    return target_020b4174(var_r6, sp0);
}

