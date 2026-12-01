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
struct Data_func_02011cc8_arg0 {
    u8 padding_0[214];
    s16 field_d6;
    u16 field_d8;
};
struct Data_func_02011d3c_arg0 {
    u8 padding_0[204];
    u32 field_cc;
};
struct Data_func_0203956c_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[140];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5384];
    u32 field_23d8;
};
struct Data_func_ov017_021e94ac_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[36];
    u32 field_255c;
    u8 padding_2560[1794];
    s16 field_2c62;
    u8 padding_2c64[7530];
    s16 field_49ce;
    u8 padding_49d0[2090];
    s16 field_51fa;
    u8 padding_51fc[17544];
    u8 field_9684;
    u8 padding_9685[79639];
    u8 field_1cd9c;
    u8 padding_1cd9d[4183];
    u32 field_1ddf4;
    u8 padding_1ddf8[20];
    u32 field_1de0c;
    u32 field_1de10;
    u8 padding_1de14[16];
    u32 field_1de24;
    u32 field_1de28;
};
struct Data_func_ov017_021f20c4_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[112828];
    u32 field_1ddf4;
};
struct Data_func_ov017_021f2358_arg0 {
    u8 padding_0[9504];
    u32 field_2520;
    u8 padding_2524[56];
    u32 field_255c;
    u8 padding_2560[9326];
    s16 field_49ce;
    u8 padding_49d0[24788];
    u8 field_aaa4;
    u8 padding_aaa5[367];
    u8 field_ac14;
    u8 padding_ac15[78331];
    u32 field_1de10;
};
struct Data_func_ov017_021f266c_arg0_field250c_field8 {
    u8 field_0;
    u8 field_1;
};
struct Data_func_ov017_021f266c_arg0_field250c {
    u8 padding_0[8];
    struct Data_func_ov017_021f266c_arg0_field250c_field8 * field_8;
};
struct Data_func_ov017_021f266c_arg0 {
    u8 padding_0[9484];
    struct Data_func_ov017_021f266c_arg0_field250c * field_250c;
    u32 field_2510;
    u8 padding_2514[11494];
    s16 field_51fa;
    u8 padding_51fc[101420];
    s32 field_1de28;
};
extern s16 target_021a2b78;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2760;
extern u32 target_021a2bb4;
extern u32 target_021a2c94;
s32 target_02001174(u8 *);
s32 target_020b3f68(s32, s32);
s32 target_020b6384(u32 *, M2C_UNK *, M2C_UNK *, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
void target_02005ba4(void *, s32);
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_0200ea20(struct Data_func_0200ea20_arg0 *, s32);
void target_02011960(struct Data_func_02011960_arg0 *, s32, s32);
void target_02011cc8(struct Data_func_02011cc8_arg0 *, s16);
void target_02011d3c(struct Data_func_02011d3c_arg0 *);
void target_0203956c(struct Data_func_0203956c_arg0 *, s32, s32);
void target_021e98b0(s32 *, s32, s32);
void target_021f20c4(struct Data_func_ov017_021f20c4_arg0 *);
void target_021f2358(struct Data_func_ov017_021f2358_arg0 *);
void target_021f266c(struct Data_func_ov017_021f266c_arg0 *);

void ov017_021e94ac_usa_recovered_types(struct Data_func_ov017_021e94ac_arg0 *arg0, void *arg1) {
    s32 temp_r0;
    s32 var_r1;
    s32 var_r1_4;
    s32 var_r1_6;
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r1_5;
    s32 var_r1_7;
    s32 var_r1_8;
    s32 var_r2;
    s32 var_r2_2;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_z;
    void *var_r5;

    temp_r0 = arg0->field_2c62;
    var_r5 = arg1;
    switch (temp_r0) {
    case 6:
        target_02011d3c((struct Data_func_02011d3c_arg0 *) (&arg0->padding_0[0x3FC] + 0x7800));
        target_021e98b0((s32 *) (&arg0->padding_0[0xE10] + 0x1D000), 0, ((u32) arg0->field_255c >> 1) - 1);
        target_021f2358((struct Data_func_ov017_021f2358_arg0 *) arg0);
        if (arg0->field_1de10 == arg0->field_1de0c) {
            var_r1 = M2C_FIELD(arg0, s16 *, 0x1DE08);
        } else {
            var_r1 = -1;
        }
        target_02011cc8((struct Data_func_02011cc8_arg0 *) (&arg0->padding_0[0x3FC] + 0x7800), var_r1);
        if (arg0->field_1de10 == arg0->field_1de0c) {
            var_r1_2 = 1;
        } else {
            var_r1_2 = 0;
        }
        target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0xCE0] + 0x8000), var_r1_2);
        target_02005ba4(&arg0->padding_0[0x364] + 0x2800, arg0->field_1de10 + 0x73);
        var_r4 = 0;
        if (arg0->field_1cd9c == 0) {
            var_r1_3 = 1;
            if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
                var_r1_3 = 0;
            }
            if (var_r1_3 == 0) {
                var_r2 = 1;
            } else {
                var_r2 = 0;
            }
            if (arg0->field_49ce == (4 - var_r2)) {
                var_r4 = 1;
            }
        }
        if (var_r4 != 0) {
            target_0200aa2c((struct Data_func_0200aa2c_arg0 *) (&arg0->padding_0[0x720] + 0x9000), 0x61);
        }
        arg0->field_9684 = (arg0->field_9684 & ~1) | (var_r4 & 1);
        break;
    case 7:
        target_02011d3c((struct Data_func_02011d3c_arg0 *) (&arg0->padding_0[0x3FC] + 0x7800));
        target_021e98b0((s32 *) (&arg0->padding_0[0x228] + 0x1DC00), 0, target_020b3f68(target_02001174((u8 *) target_0200c3cc(&target_021a2760, arg0->field_51fa + 0xE001D)), 0xB) - 1);
        target_021f266c((struct Data_func_ov017_021f266c_arg0 *) arg0);
        if (arg0->field_1de28 == arg0->field_1de24) {
            var_r1_4 = M2C_FIELD(arg0, s16 *, 0x1DE20);
        } else {
            var_r1_4 = -1;
        }
        target_02011cc8((struct Data_func_02011cc8_arg0 *) (&arg0->padding_0[0x3FC] + 0x7800), var_r1_4);
        if (arg0->field_1de28 == arg0->field_1de24) {
            var_r1_5 = 1;
        } else {
            var_r1_5 = 0;
        }
        target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0xCE0] + 0x8000), var_r1_5);
        target_02005ba4(&arg0->padding_0[0x364] + 0x2800, arg0->field_1de28 + 0x73);
        arg0->field_9684 &= ~1;
        break;
    default:
        struct Data_func_ov017_021f20c4_arg0 * call_value_79_0 = (struct Data_func_ov017_021f20c4_arg0 *)((struct Data_func_ov017_021f20c4_arg0 *) arg0);
        target_02011d3c((struct Data_func_02011d3c_arg0 *) (&arg0->padding_0[0x14C] + 0x6400));
        target_021e98b0((s32 *) (&arg0->padding_0[0x1F4] + 0x1DC00), 0, ((u32) arg0->field_2534 >> 1) - 1);
        target_021f20c4(call_value_79_0);
        if (arg0->field_1ddf4 == target_021a2bb4) {
            var_r1_6 = target_021a2b78;
        } else {
            var_r1_6 = -1;
        }
        target_02011cc8((struct Data_func_02011cc8_arg0 *) (&arg0->padding_0[0x14C] + 0x6400), var_r1_6);
        if (arg0->field_1ddf4 == target_021a2bb4) {
            var_r1_7 = 1;
        } else {
            var_r1_7 = 0;
        }
        target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x28C] + 0x7800), var_r1_7);
        target_02005ba4(&arg0->padding_0[0x364] + 0x2800, arg0->field_1ddf4 + 0x73);
        var_r4_2 = 0;
        if (arg0->field_1cd9c == 0) {
            var_r1_8 = 1;
            if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
                var_r1_8 = 0;
            }
            if (var_r1_8 != 0) {
                var_r2_2 = 1;
            } else {
                var_r2_2 = 2;
            }
            if ((u32) target_021a2bb4 >= (u32) (((u32) arg0->field_2534 >> 1) - var_r2_2)) {
                var_r4_2 = 1;
            }
        }
        if (var_r4_2 != 0) {
            target_0200aa2c((struct Data_func_0200aa2c_arg0 *) (&arg0->padding_0[0x720] + 0x9000), 0x5F);
        }
        arg0->field_9684 = (arg0->field_9684 & ~1) | (var_r4_2 & 1);
        if (target_021a2c94 == 2 || target_021a2c94 == 5) {
            target_0203956c((struct Data_func_0203956c_arg0 *) arg0, (s32) target_0200c3cc(&target_021a2760, arg0->field_1ddf4 + 0xF005D), 0);
        } else {
            target_0203956c((struct Data_func_0203956c_arg0 *) arg0, (s32) target_0200c3cc(&target_021a2760, arg0->field_1ddf4 + 0xF0053), 0);
        }
        break;
    }
    if (var_r5 != NULL) {
        var_r5 = (void *) target_020b6384((u32 *) var_r5, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r5 == NULL) {
        return;
    }
    target_02011960((struct Data_func_02011960_arg0 *) var_r5, 0, 1);
}
