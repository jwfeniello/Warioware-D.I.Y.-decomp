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
    u8 padding_0[120];
    s16 field_78;
};
struct Data_func_02037cf8_arg1 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov018_021ef384_arg0 {
    u8 padding_0[116178];
    u8 field_1c5d2;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void target_02005ba4(void *, s32);
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02037cf8(void *, struct Data_func_02037cf8_arg1 *, s32, s32);

void ov018_021ef384_usa_m2c_records_sweep_sp2p4_natural(struct Data_func_ov018_021ef384_arg0 *arg0, void *arg1) {
    s32 outgoing_0;
    s32 var_r2;

    if (arg0->field_1c5d2 != 0) {
        arg0->field_1c5d2 = 0;
        outgoing_0 = 0;
        target_02037bd4(arg0, arg1, 0U, 1, outgoing_0);
        target_0200aa2c((struct Data_func_0200aa2c_arg0 *) (&arg0->padding_0[0x1BC] + 0xDC00), 0xAE);
        M2C_FIELD(arg0, s16 *, 0xDD0A) = 0x6E;
        target_02005ba4(&arg0->padding_0[0x5A0] + 0x2000, 0x4B);
    } else {
        arg0->field_1c5d2 = 1;
        outgoing_0 = 2;
        target_02037bd4(arg0, arg1, 1U, 1, outgoing_0);
        target_0200aa2c((struct Data_func_0200aa2c_arg0 *) (&arg0->padding_0[0x1BC] + 0xDC00), 0xB0);
        M2C_FIELD(arg0, s16 *, 0xDD0A) = (s16) ((M2C_FIELD(arg0, s32 *, 0x209EC) * 0x14) + 0x46);
        target_02005ba4(&arg0->padding_0[0x5A0] + 0x2000, 0x4A);
    }
    if (arg0->field_1c5d2 == 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    target_02037cf8(arg0, (struct Data_func_02037cf8_arg1 *) arg1, var_r2, 0);
}

