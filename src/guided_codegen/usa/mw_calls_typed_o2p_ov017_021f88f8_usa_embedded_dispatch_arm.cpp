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

struct Data_func_01ff8364_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
};
struct Data_func_01ff87fc_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02003b50_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u32 field_50;
    u32 field_54;
    u32 field_58;
    u32 field_5c;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u32 field_7c;
    u32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 field_90;
    u32 field_94;
    u32 field_98;
    u32 field_9c;
    u32 field_a0;
    u32 field_a4;
    u32 field_a8;
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
    u32 field_bc;
    u32 field_c0;
    u32 field_c4;
    u32 field_c8;
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u32 field_d8;
    u32 field_dc;
    u32 field_e0;
    u32 field_e4;
    u32 field_e8;
    u32 field_ec;
    u32 field_f0;
    u32 field_f4;
    u8 field_f8;
    u8 padding_f9[3];
    u32 field_fc;
    u8 field_100;
    u8 padding_101[3];
    u32 field_104;
    u8 field_108;
    u8 padding_109[3];
    u32 field_10c;
    u8 field_110;
    u8 padding_111[3];
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u32 field_120;
    u32 field_124;
    u32 field_128;
    u32 field_12c;
    u32 field_130;
    u32 field_134;
    u32 field_138;
    u32 field_13c;
    u32 field_140;
    u32 field_144;
    u32 field_148;
    u32 field_14c;
    u32 field_150;
    u32 field_154;
    u32 field_158;
    u32 field_15c;
    u32 field_160;
    u32 field_164;
    u32 field_168;
    u32 field_16c;
    u32 field_170;
    u32 field_174;
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u32 field_188;
    u32 field_18c;
    u32 field_190;
    u32 field_194;
    u32 field_198;
    u32 field_19c;
    u32 field_1a0;
    u32 field_1a4;
    u32 field_1a8;
    u32 field_1ac;
    u32 field_1b0;
    u32 field_1b4;
    u32 field_1b8;
    u32 field_1bc;
    u32 field_1c0;
    u32 field_1c4;
    u32 field_1c8;
    u32 field_1cc;
    u32 field_1d0;
    u8 padding_1d4[8];
    u32 field_1dc;
    u32 field_1e0;
    u32 field_1e4;
    u32 field_1e8;
    u32 field_1ec;
    u32 field_1f0;
    u32 field_1f4;
    u32 field_1f8;
    u32 field_1fc;
    u32 field_200;
    u32 field_204;
    u32 field_208;
    u32 field_20c;
    u32 field_210;
    u32 field_214;
    u32 field_218;
    u32 field_21c;
    u8 field_220;
    u8 padding_221[3];
    u32 field_224;
    u8 field_228;
    u8 padding_229[3];
    u32 field_22c;
    u8 field_230;
    u8 padding_231[3];
    u32 field_234;
    u8 field_238;
    u8 padding_239[3];
    u32 field_23c;
    u32 field_240;
    u32 field_244;
    u32 field_248;
    u32 field_24c;
    u32 field_250;
    u32 field_254;
    u8 field_258;
    u8 field_259;
    u8 padding_25a[2];
    u32 field_25c;
    u32 field_260;
    u32 field_264;
};
struct Data_func_02008dec_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
};
struct Data_func_0200aa84_arg0 {
    u16 field_0;
    u8 padding_2[22];
    u32 field_18;
    u32 field_1c;
    u8 padding_20[48];
    u32 field_50;
    u8 padding_54[72];
    u16 field_9c;
};
struct Data_func_0200e360_arg0 {
    u8 padding_0[60];
    s16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
    u8 padding_4c[12];
    u32 field_58;
    u8 padding_5c[72];
    u32 field_a4;
    s32 field_a8;
    u32 field_ac;
    s32 field_b0;
    u32 field_b4;
    s32 field_b8;
};
struct Data_func_0200e4a4_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
};
struct Data_func_0200ee2c_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_func_0200ee5c_arg0 {
    u8 padding_0[172];
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_0200f084_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_func_02012198_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[188];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_func_020176c4_arg0 {
    u8 padding_0[64];
    u32 field_40;
};
struct Data_func_020378f8_arg0 {
    u8 padding_0[8928];
    u32 field_22e0;
};
struct Data_func_02038d04_arg0 {
    u32 field_0;
    u8 padding_4[8988];
    u32 field_2320;
};
struct Data_func_02038d58_arg0 {
    u32 field_0;
    u8 padding_4[8988];
    u32 field_2320;
};
struct Data_func_02038d8c_arg0 {
    u8 padding_0[9413];
    u8 field_24c5;
};
struct Data_func_0203b2e8_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_0203b2e8_arg0 {
    struct Data_func_0203b2e8_arg0_field0 * field_0;
    u8 padding_4[212];
    u32 field_d8;
    u32 field_dc;
};
struct Data_func_ov017_021df070_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[8];
    u32 field_24d8;
    u32 field_24dc;
    u8 padding_24e0[8];
    u32 field_24e8;
    u32 field_24ec;
    u8 padding_24f0[44];
    u32 field_251c;
    u32 field_2520;
    u8 padding_2524[137524];
    u32 field_23e58;
    u32 field_23e5c;
};
struct Data_func_ov017_021df994_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[8];
    u32 field_24d8;
    u32 field_24dc;
    u8 padding_24e0[8];
    u32 field_24e8;
    u32 field_24ec;
    u8 padding_24f0[44];
    u32 field_251c;
    u32 field_2520;
    u8 padding_2524[137524];
    u32 field_23e58;
    u32 field_23e5c;
};
struct Data_func_ov017_021f5d68_arg0 {
    u8 padding_0[122196];
    u32 field_1dd54;
    u8 padding_1dd58[4];
    u32 field_1dd5c;
};
struct Data_func_ov017_021f5da8_arg0 {
    u8 padding_0[122200];
    u32 field_1dd58;
    u8 padding_1dd5c[4];
    u32 field_1dd60;
};
struct Data_func_ov017_021f61d4_arg0 {
    u8 padding_0[9500];
    u32 field_251c;
    u32 field_2520;
    u8 padding_2524[108712];
    u8 field_1cdcc;
    u8 field_1cdcd;
};
struct Data_func_ov017_021f6358_arg0 {
    u8 padding_0[118164];
    u32 field_1cd94;
    u8 padding_1cd98[4104];
    u32 field_1dda0;
    u32 field_1dda4;
    u32 field_1dda8;
    u32 field_1ddac;
};
struct Data_func_ov017_021f74ac_arg0_field38 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov017_021f74ac_arg0 {
    u32 field_0;
    u8 padding_4[52];
    struct Data_func_ov017_021f74ac_arg0_field38 * field_38;
    u8 padding_3c[35340];
    u8 field_8a48;
};
struct Data_func_ov017_021f88f8_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov017_021f88f8_arg0 {
    u8 padding_0[56];
    struct Data_func_ov017_021f88f8_arg0_field38 * field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
};
struct Data_func_ov017_021f8a0c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[64371];
    u32 field_fbcc;
    u8 padding_fbd0[4];
    u32 field_fbd4;
};
struct Data_func_ov017_021f8b90_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[63539];
    u32 field_f88c;
    u32 field_f890;
};
struct Data_func_ov017_021f8c24_arg0 {
    u8 padding_0[64452];
    u32 field_fbc4;
    u8 padding_fbc8[4];
    u32 field_fbcc;
    u32 field_fbd0;
    u32 field_fbd4;
};
struct Data_func_ov017_021f8c24_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov017_021f8fec_arg0 {
    u8 padding_0[68];
    s32 field_44;
    u8 padding_48[16];
    u8 field_58;
    u8 padding_59[59];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[80];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[64204];
    u8 field_fbc0;
    u8 padding_fbc1[15];
    u32 field_fbd0;
};
struct Data_func_ov017_021f9178_arg0 {
    u8 padding_0[63628];
    u32 field_f88c;
    u32 field_f890;
    u8 padding_f894[828];
    u32 field_fbd0;
};
struct Data_func_ov017_021fd148_arg0 {
    u8 padding_0[64464];
    u32 field_fbd0;
};
struct Data_func_ov017_021fdd2c_arg0 {
    u8 padding_0[64464];
    u32 field_fbd0;
    u32 field_fbd4;
};
struct Data_func_ov017_021fe188_arg0 {
    u8 padding_0[64464];
    u32 field_fbd0;
};
struct Data_func_ov017_021fe400_arg0 {
    u8 padding_0[64464];
    u32 field_fbd0;
};
struct Data_func_ov017_021fe5a8_arg0 {
    u8 padding_0[10108];
    u8 field_277c;
    u8 padding_277d[367];
    u8 field_28ec;
    u8 padding_28ed[367];
    u8 field_2a5c;
    u8 padding_2a5d[367];
    u8 field_2bcc;
    u8 padding_2bcd[367];
    u8 field_2d3c;
    u8 padding_2d3d[367];
    u8 field_2eac;
    u8 padding_2ead[367];
    u8 field_301c;
    u8 padding_301d[367];
    u8 field_318c;
    u8 padding_318d[367];
    u8 field_32fc;
    u8 padding_32fd[367];
    u8 field_346c;
    u8 padding_346d[51043];
    u32 field_fbd0;
};
struct Data_func_ov017_021fefa4_arg0 {
    u8 padding_0[37316];
    u8 field_91c4;
    u8 padding_91c5[367];
    u8 field_9334;
};
struct Data_func_ov017_021ff0c4_arg0 {
    u8 padding_0[42240];
    u16 field_a500;
    u8 padding_a502[366];
    u16 field_a670;
    u8 padding_a672[366];
    u16 field_a7e0;
    u8 padding_a7e2[21486];
    u32 field_fbd0;
};
struct Data_func_ov017_021ff4e0_arg0 {
    u8 padding_0[44988];
    u32 field_afbc;
    u8 padding_afc0[19464];
    u8 field_fbc8;
    u8 padding_fbc9[7];
    u32 field_fbd0;
    u32 field_fbd4;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02205524;
extern s32 target_021a2ba0;
extern s32 target_021a2c24;
extern s32 target_021a2c64;
extern s32 target_021a2c94;
extern s32 target_021a2d24;
extern struct Data_func_02003b50_arg0 target_020c94f4;
extern u32 target_021a2760;
extern u8 *target_021cb850;
extern "C" s32 target_0200aa84(struct Data_func_0200aa84_arg0 *);
extern "C" s32 target_02031458(s32, s32, s32);
extern "C" s32 target_021f5d68(struct Data_func_ov017_021f5d68_arg0 *);
extern "C" s32 target_021f5da8(struct Data_func_ov017_021f5da8_arg0 *);
extern "C" s32 target_021ff7f0(void *, s32);
extern "C" s8 * target_0200c3cc(M2C_UNK *, s32);
extern "C" u16 target_0203127c(s32, s32);
extern "C" u16 target_0203135c(s32);
extern "C" u16 target_02031868(u8);
extern "C" u32 target_0200e360(struct Data_func_0200e360_arg0 *);
extern "C" u8 target_02030fec(s32, s32);
extern "C" void * target_021df070(struct Data_func_ov017_021df070_arg0 *);
extern "C" void * target_021df994(struct Data_func_ov017_021df994_arg0 *);
extern "C" void target_01ff8364(struct Data_func_01ff8364_arg0 *);
extern "C" void target_01ff87fc(struct Data_func_01ff87fc_arg0 *, s32, s32, s32, s32);
extern "C" void target_0200274c(void);
extern "C" void target_02005ba4(void *, s32);
extern "C" void target_02008dec(struct Data_func_02008dec_arg0 *);
extern "C" void target_0200c390(M2C_UNK *, s32);
extern "C" void target_0200e4a4(struct Data_func_0200e4a4_arg0 *);
extern "C" void target_0200ee2c(struct Data_func_0200ee2c_arg0 *, s32);
extern "C" void target_0200ee5c(struct Data_func_0200ee5c_arg0 *, s32, s32, s32);
extern "C" void target_0200f084(struct Data_func_0200f084_arg0 *, s16, s32, u16, u8);
extern "C" void target_0200f144(void *, void *, u16, s32);
extern "C" void target_0200f274(void *, u16);
extern "C" void target_02012198(struct Data_func_02012198_arg0 *, s32, s32, s32, u8);
extern "C" void target_020176c4(struct Data_func_020176c4_arg0 *, s32);
extern "C" void target_0202c25c(M2C_UNK *);
extern "C" void target_0202c45c(s32, s32, u32 *, u32);
extern "C" void target_02035ad4(void);
extern "C" void target_020378f8(struct Data_func_020378f8_arg0 *, s32, s32);
extern "C" void target_02037bd4(void *, void *, u8, s32, s32);
extern "C" void target_02038cf0(void);
extern "C" void target_02038d04(struct Data_func_02038d04_arg0 *);
extern "C" void target_02038d58(struct Data_func_02038d58_arg0 *);
extern "C" void target_02038d8c(struct Data_func_02038d8c_arg0 *);
extern "C" void target_02039d4c(void *, s32);
extern "C" void target_0203b2e8(struct Data_func_0203b2e8_arg0 *);
extern "C" void target_021e4664(s32 *, s32, s32);
extern "C" void target_021f8a0c(struct Data_func_ov017_021f8a0c_arg0 *);
extern "C" void target_021fd148(struct Data_func_ov017_021fd148_arg0 *, s32, s32);
extern "C" void target_021fdd2c(struct Data_func_ov017_021fdd2c_arg0 *, s32, s32, s32);
extern "C" void target_021fe188(struct Data_func_ov017_021fe188_arg0 *);
extern "C" void target_021fe400(struct Data_func_ov017_021fe400_arg0 *);
extern "C" void target_021fe5a8(struct Data_func_ov017_021fe5a8_arg0 *);
extern "C" void target_021fefa4(struct Data_func_ov017_021fefa4_arg0 *, s32);
extern "C" void target_021fefd0(void *, s32, s32);
extern "C" void target_021ff044(void *, s32, s32, s32);
extern "C" void target_021ff0c4(struct Data_func_ov017_021ff0c4_arg0 *, s32, s32, s32, s32);
extern "C" void target_021ff348(void *, u32);
extern "C" void target_021ff414(void *, s32);
extern "C" void target_021ff4e0(struct Data_func_ov017_021ff4e0_arg0 *, s32);


struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int method9(...); };
extern "C" void ov017_021f88f8_usa_embedded_dispatch(struct Data_func_ov017_021f88f8_arg0 *arg0) {
    s32 var_r7;

    target_02035ad4();
    target_02008dec((struct Data_func_02008dec_arg0 *) (&arg0->padding_3c[0x5B4] + 0x2000));
    target_02008dec((struct Data_func_02008dec_arg0 *) (&arg0->padding_3c[0x1C8] + 0x2400));
    target_02008dec((struct Data_func_02008dec_arg0 *) (&arg0->padding_3c[0x1DC] + 0x2400));
    target_02008dec((struct Data_func_02008dec_arg0 *) (&arg0->padding_3c[0x218] + 0x2400));
    ((CallTable9 *)((u8 *)arg0 + 0x38))->method9();
    if (arg0->field_24c8 != 0) {
        target_0200274c();
        arg0->field_24c8 = 0;
    }
    if (arg0->field_24cc != 0) {
        target_0200274c();
        arg0->field_24cc = 0;
    }
    target_01ff8364((struct Data_func_01ff8364_arg0 *) (&arg0->padding_3c[0x9C] + 0x2400));
    var_r7 = 0;
    do {
        target_01ff8364((struct Data_func_01ff8364_arg0 *) ((var_r7 * 0x28) + (s32) (((u8 *)arg0)+ 0x2500)));
        var_r7 += 1;
    } while (var_r7 < 4);
    target_01ff8364((struct Data_func_01ff8364_arg0 *) (&arg0->padding_3c[0x564] + 0x2000));
    target_01ff8364((struct Data_func_01ff8364_arg0 *) (&arg0->padding_3c[0x9C] + 0x2400));
    target_0203b2e8((struct Data_func_0203b2e8_arg0 *) (&arg0->padding_3c[0x39C] + 0xF800));
    target_0200c390((s32 *) &target_021a2760, 0x10);
    target_0200c390((s32 *) &target_021a2760, 0x11);
    target_0200c390((s32 *) &target_021a2760, 0xE);
    target_0200c390((s32 *) &target_021a2760, 0xF);
}