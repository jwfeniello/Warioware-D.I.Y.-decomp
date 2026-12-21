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

struct Data_func_0202cac8_arg0 {
    u8 padding_0[166680];
    u32 field_28b18;
    u8 padding_28b1c[72];
    u32 field_28b64;
};
struct Data_func_02040c78_arg0 {
    u8 padding_0[39300];
    u32 field_9984;
    u8 padding_9988[20];
    u16 field_999c;
    u8 padding_999e[66];
    u32 field_99e0;
};
struct Data_func_02043378_arg0 {
    u8 padding_0[216];
    u32 field_d8;
};
struct Data_func_ov005_02203060_arg0 {
    u8 padding_0[313104];
    s32 field_4c710;
    u32 field_4c714;
    u8 field_4c718;
};
struct Data_func_ov005_022032f8_arg0 {
    u8 padding_0[9556];
    u32 field_2554;
    u8 padding_2558[136376];
    u32 field_23a10;
    u32 field_23a14;
    u8 padding_23a18[24472];
    u32 field_299b0;
    s32 field_299b4;
    u8 field_299b8;
    u8 padding_299b9[3];
    u32 field_299bc;
};
struct Data_func_ov005_022034b4_arg0 {
    u8 padding_0[9553];
    u8 field_2551;
    u8 padding_2552[166];
    u32 field_25f8;
    u8 padding_25fc[160660];
    u8 field_29990;
    u8 padding_29991[1];
    u8 field_29992;
    u8 padding_29993[1];
    u32 field_29994;
    u32 field_29998;
    u32 field_2999c;
    u32 field_299a0;
    u32 field_299a4;
    u32 field_299a8;
};
struct Data_func_ov005_022035c4_arg0 {
    u8 padding_0[9553];
    u8 field_2551;
    u8 padding_2552[2];
    u32 field_2554;
    u8 padding_2558[84];
    u8 field_25ac;
    u8 padding_25ad[49];
    u8 field_25de;
    u8 padding_25df[25];
    u32 field_25f8;
    u8 padding_25fc[96152];
    u8 field_19d94;
    u8 padding_19d95[39279];
    s32 field_23704;
    u8 padding_23708[25224];
    u8 field_29990;
    u8 field_29991;
    u8 padding_29992[14];
    u32 field_299a0;
    u32 field_299a4;
    u32 field_299a8;
    s32 field_299ac;
};
struct Data_func_ov005_02203e34_arg0 {
    u8 padding_0[504];
    u32 field_1f8;
    u32 field_1fc;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_021a3a24;
extern s32 target_021a6a24;
s32 target_0202cac8(struct Data_func_0202cac8_arg0 *, M2C_UNK *);
s32 target_02040c78(struct Data_func_02040c78_arg0 *, s32);
s32 target_02203e34(struct Data_func_ov005_02203e34_arg0 *);
void target_02005c44(void *, s32);
void target_02043378(struct Data_func_02043378_arg0 *, M2C_UNK *);
void target_02202f8c(void *, s32, s32);
void target_022032f8(struct Data_func_ov005_022032f8_arg0 *);
void target_022034b4(struct Data_func_ov005_022034b4_arg0 *, s32, s32, u32);

void ov005_02203060_eur_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov005_02203060_arg0 *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;

    if ((arg0->field_4c718 != 0) && (target_02203e34((struct Data_func_ov005_02203e34_arg0 *) arg0) == 0)) {
        return;
    }
    temp_r0 = arg0->field_4c710;
    if (temp_r0 <= 0) {
        return;
    }
    temp_r0_2 = temp_r0 - 1;
    arg0->field_4c710 = temp_r0_2;
    if (temp_r0_2 != 0) {
        return;
    }
    target_02005c44(&arg0->padding_0[0x4C708], (s32) arg0->field_4c714);
}

void ov005_022035c4_eur_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov005_022035c4_arg0 *arg0) {
    s32 temp_r0;
    s32 temp_r1_4;
    u32 temp_r1;
    u32 temp_r1_2;
    u32 temp_r1_3;

    temp_r1 = arg0->field_25f8;
    if (temp_r1 != 0) {
        arg0->field_25f8 = temp_r1 - 1;
    }
    if ((arg0->field_29990 == 0) && (arg0->field_2551 == 0)) {
        if (target_0202cac8((struct Data_func_0202cac8_arg0 *) &target_021a3a24, &target_021a6a24) != 0) {
            arg0->field_2551 = 1;
        }
    }
    if ((arg0->field_29990 != 0) && (target_0202cac8((struct Data_func_0202cac8_arg0 *) &target_021a3a24, &target_021a6a24) != 0)) {
        arg0->field_29990 = 0;
        arg0->field_2551 = 1;
        temp_r1_2 = arg0->field_299a0;
        if (temp_r1_2 != 3) {
            target_022034b4((struct Data_func_ov005_022034b4_arg0 *) arg0, (s32) temp_r1_2, (s32) arg0->field_299a4, arg0->field_299a8);
            arg0->field_299a0 = 3;
        }
    }
    if (arg0->field_29991 != 0) {
        temp_r0 = arg0->field_299ac;
        if (temp_r0 < 1) {
            arg0->field_299ac = temp_r0 + 1;
        } else {
            arg0->field_29991 = 0;
            target_022032f8((struct Data_func_ov005_022032f8_arg0 *) arg0);
        }
    }
    if (arg0->field_2551 != 0) {
        temp_r1_3 = arg0->field_2554;
        if (temp_r1_3 != 0) {
            if (arg0->field_25f8 != 0) {
                return;
            }
            target_02043378((struct Data_func_02043378_arg0 *) (&arg0->padding_0[0x35C] + 0x23400), (s32 *) temp_r1_3);
            if (((u32) (arg0->field_19d94 << 0x1C) >> 0x1F) != 0) {
                temp_r1_4 = arg0->field_23704;
                if ((temp_r1_4 >= 0) && (arg0->field_25de != 0) && ((arg0->field_25ac == 0) || (target_02040c78((struct Data_func_02040c78_arg0 *) (&arg0->padding_0[0x174] + 0x19C00), temp_r1_4) == 0))) {
                    target_02202f8c(arg0, 1, 0);
                }
            }
            arg0->field_2554 = 0;
        }
    }
}

