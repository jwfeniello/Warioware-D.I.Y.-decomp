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

struct Data_func_02005a54_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_func_0203a388_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[34];
    u16 field_e4e;
    u8 padding_e50[120];
    u32 field_ec8;
    u32 field_ecc;
};
struct Data_func_0203a860_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
};
struct Data_func_ov019_021e97f0_arg0 {
    u8 padding_0[177968];
    u32 field_2b730;
    u8 padding_2b734[212];
    u32 field_2b808;
};
struct Data_func_ov019_021e97f0_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov019_021fc034_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[152];
    s32 field_2b808;
};
struct Data_func_ov019_021fe22c_arg0 {
    u8 padding_0[178028];
    u32 field_2b76c;
    u8 padding_2b770[152];
    s32 field_2b808;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern struct Data_func_02005a54_arg0 target_020ca4d8;
u16 * target_02005a54(struct Data_func_02005a54_arg0 *);
void target_02005c44(void *, s32);
void target_0200f220(void *, void *, u16, s32);
void target_0203a388(struct Data_func_0203a388_arg0 *);
void target_0203a860(struct Data_func_0203a860_arg0 *);
void target_021fc034(struct Data_func_ov019_021fc034_arg0 *);
void target_021fe22c(struct Data_func_ov019_021fe22c_arg0 *);

void ov019_021e97f0_eur_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov019_021e97f0_arg0 *arg0, struct Data_func_ov019_021e97f0_arg1 *arg1) {
    u32 temp_r0;

    if (arg0->field_2b808 == arg1->field_bc) {
        return;
    }
    if ((u32) M2C_FIELD(target_02005a54(&target_020ca4d8), u16 *, 2) < 0x20U) {
        return;
    }
    if ((u32) M2C_FIELD(target_02005a54(&target_020ca4d8), u16 *, 2) >= 0xA8U) {
        return;
    }
    arg0->field_2b808 = (u32) arg1->field_bc;
    target_0203a388((struct Data_func_0203a388_arg0 *) arg0);
    target_0200f220(&arg0->padding_0[0x650] + 0x16000, arg1, 8U, 4);
    temp_r0 = arg0->field_2b730;
    switch (temp_r0) {
    case 0xD:
        target_021fc034((struct Data_func_ov019_021fc034_arg0 *) arg0);
        break;
    case 0x41:
        target_021fe22c((struct Data_func_ov019_021fe22c_arg0 *) arg0);
        break;
    }
    target_02005c44(&arg0->padding_0[0x1D8] + 0x2800, 0xE);
    target_0203a860((struct Data_func_0203a860_arg0 *) arg0);
}

