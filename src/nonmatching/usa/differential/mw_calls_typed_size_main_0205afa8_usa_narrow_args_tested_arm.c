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

struct Data_func_02055200_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02057304_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
    u8 padding_14[12];
    u32 field_20;
};
struct Data_func_02057324_arg0 {
    u8 padding_0[76];
    u32 field_4c;
};
struct Data_func_02057848_arg0 {
    u8 padding_0[404];
    u32 field_194;
};
struct Data_func_0205afa8_arg1 {
    u8 padding_0[352];
    u32 field_160;
};
s32 target_020551f8(u32 *);
s32 target_02055200(struct Data_func_02055200_arg0 *);
s32 target_02056f1c(void *, M2C_UNK *, s32);
s32 target_0205701c(void *, M2C_UNK *, u32);
s32 target_02057324(struct Data_func_02057324_arg0 *);
s32 target_02057848(struct Data_func_02057848_arg0 *, s8 *, u32);
void target_02057304(struct Data_func_02057304_arg0 *);

s32 main_0205afa8_usa_narrow_args(u32 *arg0, struct Data_func_0205afa8_arg1 *arg1) {
    s8 sp0;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_r0;
    struct Data_func_02055200_arg0 *temp_r4;
    u32 temp_r0;
    u32 temp_r1;
    u32 var_r5;

    temp_r4 = M2C_FIELD(*arg0, struct Data_func_02055200_arg0 **, 8);
    var_r5 = 0;
    M2C_FIELD(&sp0, s8 *, 0) = 0;
    M2C_FIELD(&sp0, s8 *, 1) = 0;
    M2C_FIELD(&sp0, s8 *, 2) = 0;
    if (M2C_FIELD(arg1->field_160, s32 *, 0x14) != 0) {
        temp_r0 = (u32) target_02055200(temp_r4);
        temp_r1 = temp_r0 >> 0x1F;
        var_r5 = 4 - (temp_r1 + ROTATE_RIGHT((temp_r0 << 0x1E) - temp_r1, 0x1E));
        if (var_r5 == 4) {
            var_r5 = 0;
        }
    }
    if (M2C_FIELD(arg1, s32 *, 0x194) == 0) {
        temp_r7 = target_020551f8((u32 *) temp_r4);
        if (target_02057848((struct Data_func_02057848_arg0 *) arg1, (s8 *) temp_r7, (u32) target_02055200(temp_r4)) == 0) {
            return 0;
        }
        if (target_02057848((struct Data_func_02057848_arg0 *) arg1, &sp0, var_r5) == 0) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
        return var_r0;
    }
    temp_r7_2 = target_020551f8((u32 *) temp_r4);
    if ((target_02056f1c(&arg1->padding_0[0x78], (s32 *) temp_r7_2, target_02055200(temp_r4)) == 0) || (target_02056f1c(&arg1->padding_0[0x78], (s32 *) &sp0, (s32) var_r5) == 0) || (target_0205701c(&arg1->padding_0[0x54], M2C_FIELD(arg1, s32 **, 0x7C), M2C_FIELD(arg1, u32 *, 0x84)) == 0)) {
        return 0;
    }
    target_02057304((struct Data_func_02057304_arg0 *) &arg1->padding_0[0x78]);
    if (target_02057324((struct Data_func_02057324_arg0 *) arg1) == 0) {
        return 0;
    }
    if (M2C_FIELD(arg1, s32 *, 0x64) == M2C_FIELD(arg1, s32 *, 0x60)) {
        target_02057304((struct Data_func_02057304_arg0 *) &arg1->padding_0[0x54]);
    }
    return 1;
}

