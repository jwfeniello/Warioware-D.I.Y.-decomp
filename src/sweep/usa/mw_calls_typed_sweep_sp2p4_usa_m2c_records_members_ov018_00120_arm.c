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

struct Data_func_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_func_0200aa2c_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_func_02039814_arg0 {
    u8 padding_0[9168];
    u32 field_23d0;
    u32 field_23d4;
};
struct Data_func_ov018_021e9834_arg0 {
    u8 padding_0[178016];
    u8 field_2b760;
    u8 field_2b761;
};
struct Data_func_ov018_021e9fbc_arg0 {
    u8 padding_0[178018];
    u8 field_2b762;
};
struct Data_func_ov018_021ea0ec_arg0 {
    u8 padding_0[11704];
    u8 field_2db8;
    u8 padding_2db9[371];
    u8 field_2f2c;
    u8 padding_2f2d[3899];
    u8 field_3e68;
    u8 padding_3e69[367];
    u8 field_3fd8;
    u8 padding_3fd9[367];
    u8 field_4148;
    u8 padding_4149[367];
    u8 field_42b8;
    u8 padding_42b9[160907];
    u32 field_2b744;
    u8 padding_2b748[2000];
    u32 field_2bf18;
    u32 field_2bf1c;
    u32 field_2bf20;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_021a2760;
extern s32 target_021a2c48;
s8 * target_0200c3cc(M2C_UNK *, s32);
void target_02005ba4(void *, s32);
void target_02005be0(struct Data_func_02005be0_arg0 *, s32);
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_02039814(struct Data_func_02039814_arg0 *, s32);
void target_020956d8(u16 *, u32, u32);
void target_021e9834(struct Data_func_ov018_021e9834_arg0 *);
void target_021ea080(void *);
void target_021ea0ec(struct Data_func_ov018_021ea0ec_arg0 *);

void ov018_021e9fbc_usa_m2c_records_members_sweep_sp2p4_byte(struct Data_func_ov018_021e9fbc_arg0 *arg0) {
    if (arg0->field_2b762 == 0) {
        target_021ea080(arg0);
    } else {
        target_02005be0((struct Data_func_02005be0_arg0 *) (&arg0->padding_0[0x84] + 0x23400), 0);
        target_02005ba4(&arg0->padding_0[0x7C] + 0x23400, 8);
        target_02039814((struct Data_func_02039814_arg0 *) arg0, (s32) target_0200c3cc(&target_021a2760, 0x130065));
        target_020956d8((u16 *) (&arg0->padding_0[0xE5] + 0x2BC00), (u32) (((void *)arg0) + 0x2B9A9), 0x114U);
        arg0->field_2b762 = 0;
        target_021e9834((struct Data_func_ov018_021e9834_arg0 *) arg0);
        target_021ea0ec((struct Data_func_ov018_021ea0ec_arg0 *) arg0);
    }
    target_0200aa2c((struct Data_func_0200aa2c_arg0 *) (&arg0->padding_0[0x1F4] + 0x5000), (s16) ((target_021a2c48 * 3) + 0x114));
}

