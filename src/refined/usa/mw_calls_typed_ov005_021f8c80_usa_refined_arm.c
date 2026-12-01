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

struct Data_func_0200aa2c_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_func_02011960_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov005_021e3bb0_arg0 {
    u8 padding_0[46632];
    s16 field_b628;
};
struct Data_func_ov005_021e3bd0_arg0 {
    u8 padding_0[46634];
    s16 field_b62a;
};
struct Data_func_ov005_021f8c80_arg0 {
    u8 padding_0[142296];
    u32 field_22bd8;
};
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_02011960(struct Data_func_02011960_arg0 *, s32, s32);
void target_021e3bb0(struct Data_func_ov005_021e3bb0_arg0 *, s16);
void target_021e3bd0(struct Data_func_ov005_021e3bd0_arg0 *, s16);

void ov005_021f8c80_usa_refined(struct Data_func_ov005_021f8c80_arg0 *arg0, s32 arg1) {
    u16 var_r1;
    u16 var_r1_2;
    u8 *temp_r0;
    u8 *temp_r0_2;

    if (arg1 != 0) {
        var_r1 = 0x37;
    } else {
        var_r1 = 0xAA;
    }
    target_021e3bd0((struct Data_func_ov005_021e3bd0_arg0 *) arg0->field_22bd8, var_r1);
    temp_r0 = &arg0->padding_0[0x2DC] + 0x4800;
    if (arg1 != 0) {
        target_0200aa2c((struct Data_func_0200aa2c_arg0 *) (temp_r0 + 0x238), 0xAA);
    } else {
        target_02011960((struct Data_func_02011960_arg0 *) (temp_r0 + 0x170), 0, 0);
    }
    if (arg1 != 0) {
        var_r1_2 = 0x3B;
    } else {
        var_r1_2 = 0xAA;
    }
    target_021e3bb0((struct Data_func_ov005_021e3bb0_arg0 *) arg0->field_22bd8, var_r1_2);
    temp_r0_2 = &arg0->padding_0[0x2DC] + 0x4800;
    if (arg1 != 0) {
        target_0200aa2c((struct Data_func_0200aa2c_arg0 *) (temp_r0_2 + 0x3A8), 0xAA);
        return;
    }
    target_02011960((struct Data_func_02011960_arg0 *) (temp_r0_2 + 0x2E0), 0, 0);
}

