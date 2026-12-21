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

struct Data_func_02005fd0_arg0 {
    u8 padding_0[872658];
    u8 field_d50d2;
    u8 padding_d50d3[1];
    u32 field_d50d4;
};
struct Data_func_0200602c_arg0 {
    u8 padding_0[872658];
    u8 field_d50d2;
};
struct Data_func_0200aacc_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_func_0200ef08_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_func_02011da4_arg0 {
    u8 padding_0[214];
    s16 field_d6;
    u16 field_d8;
};
struct Data_func_ov017_021e7a38_arg0 {
    u8 padding_0[11362];
    s16 field_2c62;
    u8 padding_2c64[7530];
    s16 field_49ce;
    u8 padding_49d0[5158];
    s16 field_5df6;
    u8 padding_5df8[94108];
    u32 field_1cd94;
    u8 padding_1cd98[4];
    u8 field_1cd9c;
    u8 padding_1cd9d[39];
    u8 field_1cdc4;
};
struct Data_func_ov017_021e8cc8_arg0 {
    u8 padding_0[11362];
    s16 field_2c62;
    u8 padding_2c64[106800];
    u32 field_1cd94;
    u8 padding_1cd98[4];
    u8 field_1cd9c;
    u8 padding_1cd9d[39];
    u8 field_1cdc4;
};
struct Data_func_ov017_021f047c_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
};
struct Data_func_ov017_021f2af0_arg0 {
    u8 padding_0[23140];
    u8 field_5a64;
    u8 padding_5a65[371];
    u8 field_5bd8;
    u8 padding_5bd9[15387];
    u8 field_97f4;
    u8 padding_97f5[367];
    u8 field_9964;
    u8 padding_9965[367];
    u8 field_9ad4;
    u8 padding_9ad5[367];
    u8 field_9c44;
    u8 padding_9c45[367];
    u8 field_9db4;
    u8 padding_9db5[5519];
    u8 field_b344;
    u8 padding_b345[72271];
    u32 field_1cd94;
    u8 padding_1cd98[6];
    u8 field_1cd9e;
    u8 padding_1cd9f[12];
    u8 field_1cdab;
    u8 padding_1cdac[3988];
    u32 field_1dd40;
    u8 padding_1dd44[92];
    s32 field_1dda0;
    s32 field_1dda4;
    s32 field_1dda8;
    s32 field_1ddac;
    u8 padding_1ddb0[28];
    u32 field_1ddcc;
    u32 field_1ddd0;
};
struct Data_func_ov017_021f2de0_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[112828];
    u32 field_1ddf4;
};
struct Data_func_ov017_021f3658_arg0 {
    u8 padding_0[9424];
    u32 field_24d0;
    u32 field_24d4;
};
struct Data_func_ov017_021f4f6c_arg0 {
    u8 padding_0[122364];
    u8 field_1ddfc;
    u8 padding_1ddfd[3];
    u32 field_1de00;
};
struct Data_func_ov017_021f5bc0_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[11206];
    s16 field_2c62;
    u8 padding_2c64[34528];
    u8 field_b344;
    u8 padding_b345[72284];
    u8 field_1cda1;
    u8 padding_1cda2[3998];
    u32 field_1dd40;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_02205fe4;
extern s32 target_0220621c;
extern struct Data_func_0200602c_arg0 target_020cad10;
s32 target_0203a8e0(void);
s32 target_021f5bc0(struct Data_func_ov017_021f5bc0_arg0 *);
void target_0200136c(M2C_UNK *);
void target_02005fd0(struct Data_func_02005fd0_arg0 *, s32);
void target_0200602c(struct Data_func_0200602c_arg0 *, s32);
void target_0200aacc(struct Data_func_0200aacc_arg0 *, s16);
void target_0200ef08(struct Data_func_0200ef08_arg0 *, s32);
void target_02011da4(struct Data_func_02011da4_arg0 *, s16);
void target_02038700(void *, void *, u8, s32, s32);
void target_021e7a38(struct Data_func_ov017_021e7a38_arg0 *);
void target_021f047c(struct Data_func_ov017_021f047c_arg0 *);
void target_021f2af0(struct Data_func_ov017_021f2af0_arg0 *);
void target_021f2de0(struct Data_func_ov017_021f2de0_arg0 *);
void target_021f3658(struct Data_func_ov017_021f3658_arg0 *, M2C_UNK *);
void target_021f4f6c(struct Data_func_ov017_021f4f6c_arg0 *);

void ov017_021e8cc8_eur_m2c_records_members_sweep_sp2p4_natural_s(struct Data_func_ov017_021e8cc8_arg0 *arg0, s32 arg1) {
    s32 outgoing_0;
    s16 temp_r0;
    s32 var_r1;
    s32 var_r1_2;
    u8 temp_r0_2;

    outgoing_0 = 0;
    target_02038700(arg0, (void *) arg1, 0U, 1, outgoing_0);
    target_021f2af0((struct Data_func_ov017_021f2af0_arg0 *) arg0);
    target_021f5bc0((struct Data_func_ov017_021f5bc0_arg0 *) arg0);
    arg0->field_1cd94 = 0;
    temp_r0 = arg0->field_2c62;
    if ((temp_r0 != 6) && (temp_r0 != 7)) {

    } else {
        target_0200aacc((struct Data_func_0200aacc_arg0 *) (&arg0->padding_0[0xE20] + 0xA000), 0xF0);
        target_0200136c(&target_02205fe4);
        target_021f3658((struct Data_func_ov017_021f3658_arg0 *) arg0, &target_0220621c);
        target_021f4f6c((struct Data_func_ov017_021f4f6c_arg0 *) arg0);
        target_0200ef08((struct Data_func_0200ef08_arg0 *) (&arg0->padding_0[0x278] + 0xDC00), 0);
    }
    target_021f2de0((struct Data_func_ov017_021f2de0_arg0 *) arg0);
    target_021f047c((struct Data_func_ov017_021f047c_arg0 *) arg0);
    target_02011da4((struct Data_func_02011da4_arg0 *) (&arg0->padding_0[0x38C] + 0x2800), M2C_FIELD(arg0, s16 *, 0x1CD98));
    target_021e7a38((struct Data_func_ov017_021e7a38_arg0 *) arg0);
    if ((target_0203a8e0() != 0) && (arg0->field_1cd9c == 0)) {
        target_0200602c(&target_020cad10, 0x10);
        temp_r0_2 = arg0->field_1cdc4;
        if (arg0->field_1cd9c == 0) {
            if (temp_r0_2 != 0) {
                var_r1 = 0x10F;
            } else {
                var_r1 = 0x164;
            }
            target_02005fd0((struct Data_func_02005fd0_arg0 *) &target_020cad10, var_r1);
            return;
        }
        if (temp_r0_2 != 0) {
            var_r1_2 = 0x14C;
        } else {
            var_r1_2 = 0x166;
        }
        target_02005fd0((struct Data_func_02005fd0_arg0 *) &target_020cad10, var_r1_2);
    }
}

