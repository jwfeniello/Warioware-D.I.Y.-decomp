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

struct Data_func_0200e4a4_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
};
struct Data_func_0200ea20_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_02011960_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_02038ca0_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov008_021e17f8_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[195275];
    u32 field_2fb24;
};
struct Data_func_ov008_021e3118_arg0 {
    u8 padding_0[151168];
    u8 field_24e80;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_021a2760;
extern s32 target_021a2bec;
extern s32 target_021a2c34;
s8 * target_0200c3cc(M2C_UNK *, s32);
void target_0200e4a4(struct Data_func_0200e4a4_arg0 *);
void target_0200ea20(struct Data_func_0200ea20_arg0 *, s32);
void target_02011960(struct Data_func_02011960_arg0 *, s32, s32);
void target_02038ca0(struct Data_func_02038ca0_arg0 *, void *, s32);
void target_021e2d8c(void *);
void target_021e3118(struct Data_func_ov008_021e3118_arg0 *);
void target_021e3244(void *);

void ov008_021e17f8_usa_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov008_021e17f8_arg0 *arg0) {
    s32 var_r3;

    arg0->field_58 &= ~0x80;
    arg0->field_2fb24 = (u32) target_021a2bec;
    if (target_021a2bec == 0) {
        var_r3 = 1;
    } else {
        var_r3 = 0;
    }
    target_021a2bec = var_r3;
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_59[0x33] + 0x24000), 0);
    target_0200e4a4((struct Data_func_0200e4a4_arg0 *) (&arg0->padding_59[0x33] + 0x24000));
    target_02011960((struct Data_func_02011960_arg0 *) ((arg0->field_2fb24 * 0x170) + (s32) (&arg0->padding_59[0x31B] + 0x24800)), 0, (target_021a2c34 * 6) + 2);
    target_021e2d8c(arg0);
    target_021e3118((struct Data_func_ov008_021e3118_arg0 *) arg0);
    target_021e3244(arg0);
    target_02038ca0((struct Data_func_02038ca0_arg0 *) arg0, &arg0->padding_59[0xCF] + 0x22400, (s32) target_0200c3cc(&target_021a2760, 0x30009));
}

