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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
struct Data_func_01ff8024_arg0 {
    u32 field_0;
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 * field_18;
    u32 field_1c;
    u32 field_20;
};
struct Data_func_01ff81c4_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u16 field_14;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_func_01ff81fc_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_func_01ff87cc_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_01ff87e8_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_01ff9bc0_arg0 {
    u32 field_0;
    u32 field_4;
    u8 padding_8[28];
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 field_27;
    u8 field_28;
    u8 field_29;
    u8 padding_2a[2];
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    u8 field_44;
    u8 field_45;
    u8 padding_46[2];
    u32 field_48;
    u32 field_4c;
    u8 padding_50[161648];
    u32 field_277c0;
};
struct Data_func_01ffae74_arg0_field4_field0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_01ffae74_arg0 {
    u8 padding_0[4];
    struct Data_func_01ffae74_arg0_field4_field0 ** field_4;
};
struct Data_func_01ffae8c_arg0_field4_field0 {
    u8 padding_0[32];
    u32 field_20;
    u8 padding_24[12];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u8 padding_3c[8];
    u32 field_44;
};
struct Data_func_01ffae8c_arg0 {
    u32 field_0;
    struct Data_func_01ffae8c_arg0_field4_field0 ** field_4;
    u8 padding_8[29];
    u8 field_25;
    u8 padding_26[2];
    u8 field_28;
    u8 padding_29[3];
    u32 field_2c;
    u32 field_30;
    u8 padding_34[8];
    u32 field_3c;
    u8 field_40;
    u8 field_41;
    u8 padding_42[2];
    u8 field_44;
    u8 field_45;
    u8 padding_46[161658];
    s32 field_277c0;
};
struct Data_func_01ffd2b8_arg0_field0 {
    u8 padding_0[58885];
    u8 field_e605;
};
struct Data_func_01ffd2b8_arg0 {
    struct Data_func_01ffd2b8_arg0_field0 * field_0;
    u8 padding_4[32];
    u8 field_24;
    u8 padding_25[7];
    u32 field_2c;
    u32 field_30;
};
struct Data_func_01ffdd64_arg0_field0 {
    u8 padding_0[58885];
    u8 field_e605;
};
struct Data_func_01ffdd64_arg0 {
    struct Data_func_01ffdd64_arg0_field0 * field_0;
    u8 padding_4[40];
    u32 field_2c;
    u8 padding_30[28];
    u32 field_4c;
};
struct Data_func_01ffddbc_arg0_field0 {
    u8 padding_0[58885];
    u8 field_e605;
};
struct Data_func_01ffddbc_arg0 {
    struct Data_func_01ffddbc_arg0_field0 * field_0;
    u8 padding_4[40];
    u32 field_2c;
    u8 padding_30[28];
    u32 field_4c;
};
struct Data_func_01ffde14_arg0_field0 {
    u8 padding_0[58885];
    u8 field_e605;
};
struct Data_func_01ffde14_arg0 {
    struct Data_func_01ffde14_arg0_field0 * field_0;
    u8 padding_4[40];
    u32 field_2c;
    u8 padding_30[28];
    u32 field_4c;
};
struct Data_func_020022b0_arg0 {
    u8 padding_0[162];
    u8 field_a2;
};
struct Data_func_020059d8_arg0 {
    u8 padding_0[2064];
    u8 field_810;
};
struct Data_func_02005b54_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_func_02093140_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[52];
    u32 field_3c;
    u8 padding_40[36];
    u32 field_64;
    u8 padding_68[4];
    u32 field_6c;
    u32 field_70;
    u32 field_74;
    u32 field_78;
    u32 field_7c;
    u32 field_80;
    u32 field_84;
    u32 field_88;
    u32 field_8c;
    u32 * field_90;
    u32 field_94;
    u32 field_98;
    u32 field_9c;
    u32 field_a0;
    u8 padding_a4[12];
    u32 field_b0;
};
struct Data_func_02093410_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_020934dc_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_02007930_arg0 {
    u32 field_0;
    u32 field_4;
    u16 field_8;
};
struct Data_func_02007a24_arg2 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_func_02007a40_arg2 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02007d10_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02007d10_arg3 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02008c18_arg0 {
    u32 field_0;
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
    u16 field_e;
    u8 field_10;
};
struct Data_func_02008c44_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_func_02008ddc_arg0 {
    u8 padding_0[14];
    u16 field_e;
};
struct Data_func_02008e20_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_func_02008fac_arg2 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_func_02008fc8_arg2 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_0200a90c_arg0 {
    u8 padding_0[12];
    s32 field_c;
    s32 field_10;
    u16 field_14;
};
struct Data_func_0200aa2c_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[12];
    u32 field_2c;
    u8 padding_30[72];
    s16 field_78;
};
struct Data_func_0200d7bc_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
    u8 padding_18[12];
    u32 field_24;
};
struct Data_func_0200d814_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_0200ea20_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_0200feb4_arg0 {
    u32 field_0;
    u8 padding_4[208];
    u8 field_d4;
};
struct Data_func_02010eb0_arg0 {
    u8 padding_0[200];
    u32 * field_c8;
    u32 field_cc;
    u32 field_d0;
};
struct Data_func_020116a4_arg0 {
    u8 padding_0[204];
    u32 field_cc;
};
struct Data_func_02011758_arg0 {
    u32 field_0;
    u8 padding_4[184];
    u8 field_bc;
    u8 padding_bd[175];
    u16 field_16c;
    u16 field_16e;
};
struct Data_func_020118bc_arg0 {
    u8 padding_0[224];
    u32 field_e0;
    u32 field_e4;
    u8 padding_e8[124];
    u16 field_164;
};
struct Data_func_02011f90_arg0 {
    u32 field_0;
    u8 padding_4[29];
    u8 field_21;
    u8 padding_22[166];
    u32 field_c8;
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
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
struct Data_func_02012838_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_02012908_arg0_field0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_ov020_021de4e0_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
    u32 field_24d0;
    u32 field_24d4;
    u32 field_24d8;
    u32 field_24dc;
    u32 field_24e0;
    u32 field_24e4;
    u32 field_24e8;
    u32 field_24ec;
    u32 field_24f0;
    u32 field_24f4;
    u32 field_24f8;
    u32 field_24fc;
    u32 field_2500;
    u32 field_2504;
    u8 padding_2508[257232];
    u8 field_411d8;
    u8 padding_411d9[3];
    u32 field_411dc;
    u32 field_411e0;
    u32 field_411e4;
    u32 field_411e8;
    u32 field_411ec;
    u32 field_411f0;
    u32 field_411f4;
    u32 field_411f8;
    u32 field_411fc;
    u32 field_41200;
    u32 field_41204;
    u8 field_41208;
    u8 padding_41209[3];
    u32 field_4120c;
    u32 field_41210;
    u32 field_41214;
    u8 padding_41218[8];
    u32 field_41220;
    u8 padding_41224[108];
    u32 field_41290;
};
struct Data_func_ov020_021de4e0_arg1 {
    u32 field_0;
    u8 padding_4[24];
    u32 field_1c;
};
struct Data_func_020933e0_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_02033220_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u8 padding_18[4288];
    u32 field_10d8;
    u32 field_10dc;
    u32 field_10e0;
    u8 field_10e4;
    u8 padding_10e5[147];
    u32 field_1178;
    u32 field_117c;
    u16 field_1180;
    u16 field_1182;
    u8 field_1184;
};
struct Data_func_02033344_arg0 {
    u32 field_0;
    u8 padding_4[4468];
    u32 field_1178;
};
struct Data_func_02034408_arg0 {
    u8 padding_0[4472];
    u32 field_1178;
};
struct Data_func_02035084_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[212];
    u32 field_110;
    u32 field_114;
    u32 field_118;
    u32 field_11c;
    u8 padding_120[16];
    u16 field_130;
    u16 field_132;
    u16 field_134;
    u16 field_136;
    u16 field_138;
    u16 field_13a;
    u16 field_13c;
    u16 field_13e;
    u32 field_140;
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u32 field_154;
    u8 padding_158[8];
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
    u8 padding_190[4];
    u16 field_194;
    u16 field_196;
    u8 field_198;
    u8 padding_199[8519];
    u32 field_22e0;
    u8 padding_22e4[84];
    u32 field_2338;
    u8 padding_233c[140];
    u32 field_23c8;
    u32 field_23cc;
    u32 field_23d0;
    u32 field_23d4;
    u32 field_23d8;
    u32 field_23dc;
    u32 field_23e0;
    u8 field_23e4;
    u8 field_23e5;
    u8 field_23e6;
    u8 padding_23e7[217];
    u32 field_24c0;
    u8 field_24c4;
    u8 field_24c5;
};
struct Data_func_02035084_arg1 {
    u32 field_0;
    u8 padding_4[16];
    u32 field_14;
};
struct Data_func_0203553c_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
};
struct Data_func_0203553c_arg1 {
    u32 field_0;
    u8 padding_4[16];
    u32 field_14;
};
struct Data_func_0203d36c_arg0 {
    u8 padding_0[200];
    u16 field_c8;
    u8 padding_ca[166];
    u8 field_170;
    u8 field_171;
    u8 field_172;
};
struct Data_func_0203d36c_arg1 {
    u8 padding_0[166];
    u8 field_a6;
    u8 field_a7;
    u8 field_a8;
    u8 field_a9;
};
struct Data_func_0203d4b8_arg0 {
    u8 padding_0[200];
    u16 field_c8;
    u8 padding_ca[166];
    u8 field_170;
    u8 field_171;
    u8 field_172;
};
struct Data_func_0203d4b8_arg1 {
    u8 padding_0[200];
    s16 field_c8;
    u8 padding_ca[166];
    u8 field_170;
    u8 field_171;
    u8 field_172;
};
struct Data_func_ov020_021de8a0_arg0 {
    u32 field_0;
    u8 padding_4[212];
    u32 field_d8;
};
struct Data_func_ov020_021e08a8_arg0_field38 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov020_021e08a8_arg0 {
    u8 padding_0[56];
    struct Data_func_ov020_021e08a8_arg0_field38 * field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
    u8 padding_24d0[8];
    u32 field_24d8;
    u32 field_24dc;
    u8 padding_24e0[8];
    u32 field_24e8;
    u32 field_24ec;
    u8 padding_24f0[8];
    u32 field_24f8;
    u32 field_24fc;
    u8 padding_2500[257300];
    u32 field_41214;
    u8 padding_41218[8];
    u32 field_41220;
};
struct Data_func_ov020_021e32fc_arg0_field0 {
    u8 padding_0[184];
    u32 field_b8;
};
struct Data_func_ov020_021e32fc_arg0_field262c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov020_021e32fc_arg0_field2704 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov020_021e32fc_arg0_field2c2c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov020_021e32fc_arg0_field6684 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov020_021e32fc_arg0_field6bac {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov020_021e32fc_arg0_field6c84 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov020_021e32fc_arg0 {
    struct Data_func_ov020_021e32fc_arg0_field0 * field_0;
    u8 padding_4[9420];
    u32 field_24d0;
    u32 field_24d4;
    u8 padding_24d8[8];
    u32 field_24e0;
    u32 field_24e4;
    u8 padding_24e8[324];
    struct Data_func_ov020_021e32fc_arg0_field262c * field_262c;
    u8 padding_2630[212];
    struct Data_func_ov020_021e32fc_arg0_field2704 * field_2704;
    u8 padding_2708[84];
    u32 field_275c;
    u8 padding_2760[144];
    u16 field_27f0;
    u16 field_27f2;
    u8 padding_27f4[220];
    u32 field_28d0;
    u8 padding_28d4[108];
    u16 field_2940;
    u8 padding_2942[30];
    u16 field_2960;
    u16 field_2962;
    u8 padding_2964[332];
    u16 field_2ab0;
    u8 padding_2ab2[30];
    u16 field_2ad0;
    u16 field_2ad2;
    u8 padding_2ad4[64];
    u32 field_2b14;
    u32 field_2b18;
    u32 field_2b1c;
    u8 padding_2b20[123];
    u8 field_2b9b;
    u8 padding_2b9c[132];
    u16 field_2c20;
    u8 padding_2c22[10];
    struct Data_func_ov020_021e32fc_arg0_field2c2c * field_2c2c;
    u8 padding_2c30[84];
    u32 field_2c84;
    u8 padding_2c88[14844];
    struct Data_func_ov020_021e32fc_arg0_field6684 * field_6684;
    u8 padding_6688[600];
    u16 field_68e0;
    u8 padding_68e2[714];
    struct Data_func_ov020_021e32fc_arg0_field6bac * field_6bac;
    u8 padding_6bb0[84];
    u32 field_6c04;
    u8 padding_6c08[124];
    struct Data_func_ov020_021e32fc_arg0_field6c84 * field_6c84;
    u8 padding_6c88[84];
    u32 field_6cdc;
    u8 padding_6ce0[23768];
    u16 field_c9b8;
    u16 field_c9ba;
    u8 padding_c9bc[216];
    u16 field_ca94;
    u16 field_ca96;
    u8 padding_ca98[216];
    u16 field_cb70;
    u16 field_cb72;
    u8 padding_cb74[192];
    u32 field_cc34;
    u8 padding_cc38[20];
    u16 field_cc4c;
    u16 field_cc4e;
    u8 padding_cc50[192];
    u32 field_cd10;
    u8 padding_cd14[20];
    u16 field_cd28;
    u16 field_cd2a;
    u8 padding_cd2c[216];
    u16 field_ce04;
    u16 field_ce06;
    u8 padding_ce08[216];
    u16 field_cee0;
    u16 field_cee2;
    u8 padding_cee4[216];
    u16 field_cfbc;
    u16 field_cfbe;
    u8 padding_cfc0[192];
    u32 field_d080;
    u8 padding_d084[20];
    u16 field_d098;
    u16 field_d09a;
    u8 padding_d09c[216];
    u16 field_d174;
    u16 field_d176;
    u8 padding_d178[216];
    u16 field_d250;
    u16 field_d252;
    u8 padding_d254[216];
    u16 field_d32c;
    u16 field_d32e;
    u8 padding_d330[192];
    u32 field_d3f0;
    u8 padding_d3f4[20];
    u16 field_d408;
    u16 field_d40a;
    u8 padding_d40c[2];
    u16 field_d40e;
    u16 field_d410;
    u8 padding_d412[58];
    u32 field_d44c;
    u8 padding_d450[16];
    u32 field_d460;
    u32 field_d464;
    u8 padding_d468[240];
    u16 field_d558;
    u8 padding_d55a[43];
    u8 field_d585;
    u8 padding_d586[54];
    u32 field_d5bc;
    u8 padding_d5c0[212020];
    u32 field_411f4;
    u8 padding_411f8[16];
    u8 field_41208;
};
struct Data_func_ov020_021e4de0_arg0 {
    u32 field_0;
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 padding_7[1025];
    u32 field_408;
    u8 padding_40c[1024];
    u32 field_80c;
    u32 field_810;
};
struct Data_func_ov020_021e089c_arg0 {
    u8 padding_0[16];
    u32 field_10;
    u8 padding_14[40];
    u32 field_3c;
};
struct Data_func_ov020_021e0a54_arg0 {
    u8 padding_0[88];
    u8 field_58;
};
struct Data_func_ov020_021e0a54_arg1 {
    u8 padding_0[180];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov020_021e0ae0_arg0 {
    u8 padding_0[88];
    u8 field_58;
};
struct Data_func_ov020_021e0ae0_arg1 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[164];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov020_021e0b4c_arg0 {
    u8 padding_0[10080];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[44720];
    u32 field_d618;
    u32 field_d61c;
};
struct Data_func_ov020_021e0c08_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[27703];
    u32 field_6c90;
    u8 padding_6c94[164];
    u32 field_6d38;
    u32 field_6d3c;
};
struct Data_func_ov020_021e0d74_arg0_field38 {
    u8 padding_0[64];
    u32 field_40;
};
struct Data_func_ov020_021e0d74_arg0_field703c {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_func_ov020_021e0d74_arg0 {
    u8 padding_0[56];
    struct Data_func_ov020_021e0d74_arg0_field38 * field_38;
    u8 padding_3c[9388];
    u32 field_24e8;
    u32 field_24ec;
    u8 padding_24f0[8];
    u32 field_24f8;
    u32 field_24fc;
    u8 padding_2500[19260];
    struct Data_func_ov020_021e0d74_arg0_field703c * field_703c;
    u8 padding_7040[18];
    s16 field_7052;
    u8 padding_7054[34];
    s16 field_7076;
    u8 padding_7078[237932];
    s32 field_411e4;
    u32 field_411e8;
};
struct Data_func_ov020_021e118c_arg0_field0 {
    u8 padding_0[180];
    u32 field_b4;
};
struct Data_func_ov020_021e118c_arg0 {
    struct Data_func_ov020_021e118c_arg0_field0 * field_0;
    u8 padding_4[266720];
    u32 field_411e4;
    u32 field_411e8;
};
struct Data_func_ov020_021e11f0_arg0_field0 {
    u8 padding_0[192];
    u32 field_c0;
    u32 field_c4;
    u32 field_c8;
    u8 padding_cc[108];
    u32 field_138;
};
struct Data_func_ov020_021e11f0_arg0_field2704 {
    u8 padding_0[64];
    u32 field_40;
};
struct Data_func_ov020_021e11f0_arg0 {
    struct Data_func_ov020_021e11f0_arg0_field0 * field_0;
    u8 padding_4[9984];
    struct Data_func_ov020_021e11f0_arg0_field2704 * field_2704;
    u8 padding_2708[88];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[368];
    u32 field_28d8;
    u8 padding_28dc[44424];
    u8 field_d664;
    u8 field_d665;
    u8 padding_d666[209730];
    u8 field_409a8;
    u8 padding_409a9[2063];
    u32 field_411b8;
    s32 field_411bc;
    u8 padding_411c0[24];
    u8 field_411d8;
    u8 padding_411d9[11];
    s32 field_411e4;
    s32 field_411e8;
    u8 padding_411ec[32];
    u32 field_4120c;
};
struct Data_func_ov020_021e1980_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_func_ov020_021e19b4_arg0_field0 {
    u8 padding_0[204];
    u32 field_cc;
    u32 field_d0;
    u8 padding_d4[100];
    u32 field_138;
};
struct Data_func_ov020_021e19b4_arg0 {
    struct Data_func_ov020_021e19b4_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[256624];
    u8 field_411d8;
    u8 padding_411d9[11];
    u32 field_411e4;
};
struct Data_func_ov020_021e1a74_arg0_field0 {
    u8 padding_0[212];
    u32 field_d4;
    u32 field_d8;
    u8 padding_dc[92];
    u32 field_138;
};
struct Data_func_ov020_021e1a74_arg0 {
    struct Data_func_ov020_021e1a74_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[516];
    u8 field_296c;
    u8 padding_296d[179];
    s32 field_2a20;
    u32 field_2a24;
    u8 padding_2a28[44092];
    u8 field_d664;
    u8 padding_d665[27];
    u8 field_d680;
    u8 padding_d681[211799];
    u8 field_411d8;
    u8 padding_411d9[11];
    u32 field_411e4;
    u8 padding_411e8[36];
    u32 field_4120c;
};
struct Data_func_ov020_021e1d5c_arg0_field0 {
    u8 padding_0[220];
    u32 field_dc;
    u32 field_e0;
    u8 padding_e4[84];
    u32 field_138;
};
struct Data_func_ov020_021e1d5c_arg0 {
    struct Data_func_ov020_021e1d5c_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[256624];
    u8 field_411d8;
    u8 padding_411d9[11];
    u32 field_411e4;
    u8 padding_411e8[24];
    u32 field_41200;
};
struct Data_func_ov020_021e1e24_arg0_field0 {
    u8 padding_0[228];
    u32 field_e4;
    u32 field_e8;
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[68];
    u32 field_138;
};
struct Data_func_ov020_021e1e24_arg0 {
    struct Data_func_ov020_021e1e24_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[944];
    u32 field_2b18;
    u32 field_2b1c;
    u8 padding_2b20[43872];
    u8 field_d680;
    u8 padding_d681[209712];
    u8 field_409b1;
    u8 field_409b2;
    u8 padding_409b3[2085];
    u8 field_411d8;
    u8 padding_411d9[11];
    u32 field_411e4;
    u8 padding_411e8[12];
    s32 field_411f4;
    u8 padding_411f8[8];
    u32 field_41200;
};
struct Data_func_ov020_021e24c8_arg0_field0 {
    u8 padding_0[260];
    u32 field_104;
    u8 padding_108[48];
    u32 field_138;
};
struct Data_func_ov020_021e24c8_arg0 {
    struct Data_func_ov020_021e24c8_arg0_field0 * field_0;
    u8 padding_4[266708];
    u8 field_411d8;
    u8 padding_411d9[11];
    s32 field_411e4;
};
struct Data_func_ov020_021e2544_arg0_field0 {
    u8 padding_0[268];
    u32 field_10c;
    u8 padding_110[40];
    u32 field_138;
};
struct Data_func_ov020_021e2544_arg0 {
    struct Data_func_ov020_021e2544_arg0_field0 * field_0;
    u8 padding_4[266708];
    u8 field_411d8;
    u8 padding_411d9[11];
    s32 field_411e4;
};
struct Data_func_ov020_021e25c0_arg0_field0 {
    u8 padding_0[256];
    u32 field_100;
    u8 padding_104[16];
    u32 field_114;
    u8 padding_118[32];
    u32 field_138;
};
struct Data_func_ov020_021e25c0_arg0 {
    struct Data_func_ov020_021e25c0_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[254536];
    u8 field_409b0;
    u8 padding_409b1[2087];
    u8 field_411d8;
    u8 padding_411d9[11];
    s32 field_411e4;
    u32 field_411e8;
};
struct Data_func_ov020_021e2e28_arg0_field0 {
    u8 padding_0[292];
    u32 field_124;
};
struct Data_func_ov020_021e2e28_arg0 {
    struct Data_func_ov020_021e2e28_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[256636];
    s32 field_411e4;
};
struct Data_func_ov020_021e2f4c_arg0_field0 {
    u8 padding_0[292];
    u32 field_124;
};
struct Data_func_ov020_021e2f4c_arg0 {
    struct Data_func_ov020_021e2f4c_arg0_field0 * field_0;
    u8 padding_4[266720];
    u32 field_411e4;
};
struct Data_func_ov020_021e2fb0_arg0_field0 {
    u8 padding_0[300];
    u32 field_12c;
};
struct Data_func_ov020_021e2fb0_arg0 {
    struct Data_func_ov020_021e2fb0_arg0_field0 * field_0;
    u8 padding_4[266720];
    u32 field_411e4;
    u32 field_411e8;
};
struct Data_func_ov020_021e3014_arg0 {
    u8 padding_0[11152];
    u32 field_2b90;
    u32 field_2b94;
    u8 padding_2b98[43756];
    u8 field_d684;
    u8 field_d685;
    u8 padding_d686[211806];
    s32 field_411e4;
};
struct Data_func_ov020_021e3108_arg0 {
    u8 padding_0[10080];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[256636];
    u32 field_411e4;
    u32 field_411e8;
};
struct Data_func_ov020_021e32a8_arg0_field0 {
    u8 padding_0[176];
    u32 field_b0;
};
struct Data_func_ov020_021e32a8_arg0 {
    struct Data_func_ov020_021e32a8_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[256636];
    u32 field_411e4;
    u32 field_411e8;
};
struct Data_func_ov020_021e3cc0_arg0_field0 {
    u8 padding_0[188];
    u32 field_bc;
};
struct Data_func_ov020_021e3cc0_arg0 {
    struct Data_func_ov020_021e3cc0_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[696];
    u32 field_2a20;
    u32 field_2a24;
    u8 padding_2a28[3];
    u8 field_2a2b;
    u8 padding_2a2c[236];
    u32 field_2b18;
    u32 field_2b1c;
    u8 padding_2b20[255684];
    u32 field_411e4;
    u32 field_411e8;
    u8 padding_411ec[12];
    u32 field_411f8;
    u8 padding_411fc[16];
    u32 field_4120c;
    s32 field_41210;
};
struct Data_func_ov020_021e3fbc_arg0_field0 {
    u8 padding_0[272];
    u32 field_110;
};
struct Data_func_ov020_021e3fbc_arg0 {
    struct Data_func_ov020_021e3fbc_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[256636];
    u32 field_411e4;
    u32 field_411e8;
    u8 padding_411ec[16];
    u32 field_411fc;
    u8 padding_41200[12];
    u32 field_4120c;
};
struct Data_func_ov020_021e4034_arg0_field0 {
    u8 padding_0[296];
    u32 field_128;
};
struct Data_func_ov020_021e4034_arg0 {
    struct Data_func_ov020_021e4034_arg0_field0 * field_0;
    u8 padding_4[10076];
    u32 field_2760;
    u32 field_2764;
    u8 padding_2768[256636];
    u32 field_411e4;
    u32 field_411e8;
    u8 padding_411ec[32];
    u32 field_4120c;
};
struct Data_func_ov020_021e40cc_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_func_ov020_021e4354_arg0_field0 {
    u8 padding_0[304];
    u32 field_130;
    u32 field_134;
};
struct Data_func_ov020_021e4354_arg0 {
    struct Data_func_ov020_021e4354_arg0_field0 * field_0;
    u8 padding_4[266708];
    u8 field_411d8;
    u8 padding_411d9[3];
    u32 field_411dc;
    u32 field_411e0;
};
struct Data_func_ov020_021e45ac_arg0 {
    u8 padding_0[266756];
    u32 field_41204;
};
struct Data_func_ov020_021e4794_arg0 {
    u8 padding_0[266744];
    s32 field_411f8;
    u8 padding_411fc[12];
    u8 field_41208;
};
struct Data_func_ov020_021e4e28_arg0_field0 {
    u8 padding_0[266744];
    u32 field_411f8;
};
struct Data_func_ov020_021e4e28_arg0 {
    struct Data_func_ov020_021e4e28_arg0_field0 * field_0;
    u8 field_4;
    u8 field_5;
    u8 field_6;
};
struct Data_func_ov020_021e4fc8_arg0_field0 {
    u8 padding_0[266740];
    u32 field_411f4;
};
struct Data_func_ov020_021e50ac_arg0_field0 {
    u8 padding_0[266744];
    u32 field_411f8;
};
struct Data_func_ov020_021e50ac_arg0 {
    struct Data_func_ov020_021e50ac_arg0_field0 * field_0;
    u8 padding_4[1];
    u8 field_5;
    u8 padding_6[1026];
    s32 field_408;
    u8 padding_40c[1024];
    u32 field_80c;
    u32 field_810;
};
struct Data_func_ov020_021e53e0_arg0 {
    u8 padding_0[4];
    u8 field_4;
    u8 field_5;
};
struct Data_func_ov020_021e54ac_arg0_field0 {
    u8 padding_0[266744];
    u32 field_411f8;
};
struct Data_func_ov020_021e54ac_arg0 {
    struct Data_func_ov020_021e54ac_arg0_field0 * field_0;
    u8 padding_4[1];
    u8 field_5;
    u8 padding_6[1026];
    s32 field_408;
    u8 padding_40c[1024];
    u32 field_80c;
    u32 field_810;
};
struct Data_func_ov020_021e57ac_arg0 {
    u8 padding_0[4];
    u8 field_4;
    u8 field_5;
};
struct Data_func_ov020_021e582c_arg0_field0 {
    u8 padding_0[266744];
    u32 field_411f8;
};
struct Data_func_ov020_021e582c_arg0 {
    struct Data_func_ov020_021e582c_arg0_field0 * field_0;
    u8 padding_4[1];
    u8 field_5;
    u8 padding_6[1026];
    s32 field_408;
    u8 padding_40c[1024];
    u32 field_80c;
    u32 field_810;
};
struct Data_func_ov020_021e5b2c_arg0 {
    u8 padding_0[4];
    u8 field_4;
    u8 field_5;
};
struct Data_func_ov020_021e5bf8_arg0_field0 {
    u8 padding_0[266744];
    u32 field_411f8;
};
struct Data_func_ov020_021e5bf8_arg0 {
    struct Data_func_ov020_021e5bf8_arg0_field0 * field_0;
    u8 padding_4[1];
    u8 field_5;
    u8 padding_6[1026];
    s32 field_408;
    u8 padding_40c[1024];
    u32 field_80c;
    u32 field_810;
};
struct Data_func_ov020_021e5ef8_arg0 {
    u8 padding_0[4];
    u8 field_4;
    u8 field_5;
};
struct Data_func_ov020_021e5fc4_arg0_field0 {
    u8 padding_0[266744];
    u32 field_411f8;
};
struct Data_func_ov020_021e5fc4_arg0 {
    struct Data_func_ov020_021e5fc4_arg0_field0 * field_0;
    u8 padding_4[1];
    u8 field_5;
    u8 padding_6[1026];
    s32 field_408;
    u8 padding_40c[1024];
    u32 field_80c;
    u32 field_810;
};
struct Data_func_ov020_021e62c4_arg0 {
    u8 padding_0[4];
    u8 field_4;
    u8 field_5;
};
struct Data_func_ov020_021e6390_arg0_field0 {
    u8 padding_0[266744];
    u32 field_411f8;
};
struct Data_func_ov020_021e6390_arg0 {
    struct Data_func_ov020_021e6390_arg0_field0 * field_0;
    u8 field_4;
    u8 field_5;
    u8 padding_6[1026];
    s32 field_408;
    u8 padding_40c[1024];
    u32 field_80c;
    u32 field_810;
};
struct Data_func_ov020_021e667c_arg0_field0 {
    u8 padding_0[266744];
    u32 field_411f8;
};
struct Data_func_ov020_021e667c_arg0 {
    struct Data_func_ov020_021e667c_arg0_field0 * field_0;
    u8 field_4;
    u8 field_5;
    u8 padding_6[1026];
    s32 field_408;
    u8 padding_40c[1024];
    u32 field_80c;
    u32 field_810;
};
extern M2C_UNK ** target_02012838_a1(struct Data_func_02012838_arg0_field0 **);
extern M2C_UNK ** target_02012908_a1(struct Data_func_02012908_arg0_field0 **);
extern s32 target_01ff8024_a1(struct Data_func_01ff8024_arg0 *);
extern s32 target_01ff80b4_a3(s32 *, s32, s32);
extern s32 target_01ff9ca0_a1(s32);
extern s32 target_01ffd2b8_a1(struct Data_func_01ffd2b8_arg0 *);
extern s32 target_01ffdd64_a1(struct Data_func_01ffdd64_arg0 *);
extern s32 target_01ffddbc_a1(struct Data_func_01ffddbc_arg0 *);
extern s32 target_01ffde14_a1(struct Data_func_01ffde14_arg0 *);
extern s32 target_0200274c_a1(s32);
extern s32 target_02005b70_a1(s32);
extern s32 target_02005fb0_a3(s32, s32, s32);
extern s32 target_02006014_a2(s32, s32);
extern s32 target_02007eb0_a1(s32);
extern s32 target_0200c4b8_a5(s32, s32, s32, s32, s32);
extern s32 target_0200cd04_a1(s32);
extern s32 target_020114b0_a8(void *, void *, s32 *, s32, void *, s32, s32, s32);
extern s32 target_02012898();
extern s32 target_02012898_a1(s32);
extern s32 target_0202a41c_a3(s32, s32, s32);
extern s32 target_0202a688_a4(s32, s32, s32, s16);
extern s32 target_0202c25c_a1(s32);
extern s32 target_0203d6e4();
extern s32 target_02093140_a6(struct Data_func_02093140_arg0 *, M2C_UNK *, s32, void *, s32, s32);
extern s32 target_020933e0_a1(struct Data_func_020933e0_arg0 *);
extern s32 target_02093410_a1(struct Data_func_02093410_arg0 *);
extern s32 target_020934dc_a1(struct Data_func_020934dc_arg0 *);
extern s32 target_021e1980_a1(struct Data_func_ov020_021e1980_arg0 *);
extern s32 target_021e4870_a0(void);
extern s32 target_021e4c80_a0(void);
extern u32 * target_0200794c_a1(u32 *);
extern u64 target_020b3f68_a2(s32, s32);
extern u64 target_020b4174_a2(u32, u32);
extern u8 target_01ffe200[];
extern u8 target_020059d8_a1(struct Data_func_020059d8_arg0 *);
extern u8 target_0202a48c_a3(M2C_UNK *, s32, s32);
extern u8 target_020c0b70[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0a78[];
extern u8 target_021a0a84[];
extern u8 target_021a0a90[];
extern u8 target_021a0ad0[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u8 target_021a2b3c[];
extern u8 target_021a2c38[];
extern u8 target_021a2c44[];
extern u8 target_021a2c54[];
extern u8 target_021a2c6c[];
extern u8 target_021a2c70[];
extern u8 target_021a2c78[];
extern u8 target_021a2c80[];
extern u8 target_021a2d24[];
extern u8 target_021a57a6[];
extern u8 target_021a5d24[];
extern u8 target_021cad24[];
extern u8 target_021e761c[];
extern u8 target_021e765c[];
extern u8 target_021e7664[];
extern u8 target_021e766c[];
extern u8 target_021e7674[];
extern u8 target_021e767e[];
extern u8 target_021e7688[];
extern u8 target_021e7692[];
extern u8 target_021e769c[];
extern u8 target_021e76a6[];
extern u8 target_021e76b0[];
extern u8 target_021e76ba[];
extern u8 target_021e76c4[];
extern u8 target_021e76ce[];
extern u8 target_021e76d8[];
extern u8 target_021e76e2[];
extern u8 target_021e77e0[];
extern u8 target_021e790c[];
extern u8 target_021e7a94[];
extern u8 target_021e7cbc[];
extern void * target_01ff81fc_a1(struct Data_func_01ff81fc_arg0 *);
extern void * target_01ff9bc0_a1(struct Data_func_01ff9bc0_arg0 *);
extern void * target_02005b54_a1(struct Data_func_02005b54_arg0 *);
extern void * target_02008c44_a1(struct Data_func_02008c44_arg0 *);
extern void * target_0200feb4_a1(struct Data_func_0200feb4_arg0 *);
extern void * target_02011758();
extern void * target_02011758_a1(struct Data_func_02011758_arg0 *);
extern void * target_02011f90_a1(struct Data_func_02011f90_arg0 *);
extern void * target_02033220_a1(struct Data_func_02033220_arg0 *);
extern void * target_02033344_a1(struct Data_func_02033344_arg0 *);
extern void * target_02035084_a2(struct Data_func_02035084_arg0 *, struct Data_func_02035084_arg1 *);
extern void * target_0203553c_a2(struct Data_func_0203553c_arg0 *, struct Data_func_0203553c_arg1 *);
extern void * target_0203d4f4();
extern void * target_021de8a0_a1(struct Data_func_ov020_021de8a0_arg0 *);
extern void target_01ff81c4_a1(struct Data_func_01ff81c4_arg0 *);
extern void target_01ff87cc_a3(struct Data_func_01ff87cc_arg0 *, s32, s32);
extern void target_01ff87e8_a1(struct Data_func_01ff87e8_arg0 *);
extern void target_01ffae74_a1(struct Data_func_01ffae74_arg0 *);
extern void target_01ffae8c_a1(struct Data_func_01ffae8c_arg0 *);
extern void target_020022b0_a1(struct Data_func_020022b0_arg0 *);
extern void target_02002878_a0(void);
extern void target_02005b84_a2(s32, s32);
extern void target_02005ba4_a0(void);
extern void target_02005bb0_a0(void);
extern void target_02005e68_a1(void *);
extern void target_02007930_a1(struct Data_func_02007930_arg0 *);
extern void target_02007a24_a3(void *, s32, struct Data_func_02007a24_arg2 *);
extern void target_02007a40_a5(void *, s32, struct Data_func_02007a40_arg2 *, s32, s32);
extern void target_02007d10_a5(struct Data_func_02007d10_arg0 *, s32, s32, struct Data_func_02007d10_arg3 *, s32);
extern void target_020086c4_a2(s32, s32);
extern void target_02008c18_a1(struct Data_func_02008c18_arg0 *);
extern void target_02008ddc_a3(struct Data_func_02008ddc_arg0 *, s16, s32);
extern void target_02008e20_a2(struct Data_func_02008e20_arg0 *, u16);
extern void target_02008fac_a3(void *, s32, struct Data_func_02008fac_arg2 *);
extern void target_02008fc8_a5(void *, s32, struct Data_func_02008fc8_arg2 *, s32, s32);
extern void target_0200a90c_a1(struct Data_func_0200a90c_arg0 *);
extern void target_0200aa2c_a2(struct Data_func_0200aa2c_arg0 *, s16);
extern void target_0200d75c_a6(void *, u16, s16, s16, s16, u8);
extern void target_0200d78c_a7(void *, u16, s16, s16, s16, u8, u8);
extern void target_0200d7bc_a8(struct Data_func_0200d7bc_arg0 *, u16, s16, s16, s16, u8, u8, s16);
extern void target_0200d814_a1(struct Data_func_0200d814_arg0 *);
extern void target_0200ea20_a2(struct Data_func_0200ea20_arg0 *, s32);
extern void target_0200f274_a4(s32, u8, u32, u32);
extern void target_02010eb0_a2(struct Data_func_02010eb0_arg0 *, void *);
extern void target_020116a4_a2(struct Data_func_020116a4_arg0 *, s32);
extern void target_020118bc_a4(struct Data_func_020118bc_arg0 *, s32, s32, s32);
extern void target_02012198_a5(struct Data_func_02012198_arg0 *, s32, s32, s32, u8);
extern void target_0202a478_a4(M2C_UNK *, s32, s32, s8);
extern void target_020343f4_a1(s32);
extern void target_02034408_a2(struct Data_func_02034408_arg0 *, s32);
extern void target_02037bd4_a5(s32, void *, u8, s32, s32);
extern void target_0203d36c_a3(struct Data_func_0203d36c_arg0 *, struct Data_func_0203d36c_arg1 *, s32);
extern void target_0203d4b8_a2(struct Data_func_0203d4b8_arg0 *, struct Data_func_0203d4b8_arg1 *);
extern void target_0208c230_a1(void **);
extern void target_0208c240_a2(s32, s32);
extern void target_0208c2dc_a1(s32 *);
extern void target_020b5f70_a5(void *, s32, s32, void *, void *);
extern void target_020b6020_a4(void *, s32, s32, void *);
extern void target_021e089c_a2(struct Data_func_ov020_021e089c_arg0 *, s32);
extern void target_021e08a8_a1(struct Data_func_ov020_021e08a8_arg0 *);
extern void target_021e32a8_a1(struct Data_func_ov020_021e32a8_arg0 *);
extern void target_021e32fc_a1(struct Data_func_ov020_021e32fc_arg0 *);
extern void target_021e3cc0_a1(struct Data_func_ov020_021e3cc0_arg0 *);
extern void target_021e41c4_a1(void *);
extern void target_021e45ac_a2(struct Data_func_ov020_021e45ac_arg0 *, s32);
extern void target_021e490c();
extern void target_021e4de0_a1(struct Data_func_ov020_021e4de0_arg0 *);
extern void target_021e4e28_a1(struct Data_func_ov020_021e4e28_arg0 *);
extern void target_021e4fac_a3(s32 *, s32, s32);
extern void target_021e5384_a3(s32 *, void *, s32);
extern void target_021e53e0_a5(struct Data_func_ov020_021e53e0_arg0 *, u32, s32, u32, u32);
extern void target_021e57ac_a5(struct Data_func_ov020_021e57ac_arg0 *, u32, s32, u32, s32);
extern void target_021e5b2c_a5(struct Data_func_ov020_021e5b2c_arg0 *, u32, s32, u32, u32);
extern void target_021e5ef8_a5(struct Data_func_ov020_021e5ef8_arg0 *, u32, s32, u32, u32);
extern void target_021e62c4_a5(struct Data_func_ov020_021e62c4_arg0 *, u32, s32, u32, u32);

void ov020_021e4624_usa_cache_types(void *arg0, void *arg1, int arg2, ushort arg3, ushort arg4, ushort slot_5)

{
  short iVar1;
  short arg3_00;

  
  iVar1 = target_01ff80b4_a3((int *)&(*(u32 *)target_01ffe200),0x68,0x98);
  target_0203d36c_a3(arg1,(struct Data_func_0203d36c_arg1 *)(uint)arg3,0);
  target_0200ea20_a2(arg1,1);
  target_0200d814_a1((struct Data_func_0200d814_arg0 *)((int)arg1 + 0x24));
  arg3_00 = (short)iVar1;
  target_0200d75c_a6((void *)((int)arg1 + 0x24),0,-1,arg3_00,-0x10,'\0');
  target_0200d7bc_a8((struct Data_func_0200d7bc_arg0 *)((int)arg1 + 0x24),arg4,-1,arg3_00,-0x10,'\x01','\x01',
                0x21);
  target_0200d7bc_a8((struct Data_func_0200d7bc_arg0 *)((int)arg1 + 0x24),slot_5,-1,arg3_00,0x1a0,
                '\0','\0',0x22);
  target_0203d36c_a3((struct Data_func_0203d36c_arg0 *)arg2,(struct Data_func_0203d36c_arg1 *)(uint)arg3,0);
  target_0200ea20_a2((struct Data_func_0200ea20_arg0 *)arg2,1);
  target_0200d814_a1((struct Data_func_0200d814_arg0 *)(arg2 + 0x24));
  target_0200d75c_a6((void *)(arg2 + 0x24),0,-1,arg3_00,-0x110,'\0');
  target_0200d75c_a6((void *)(arg2 + 0x24),arg4,-1,arg3_00,-0x110,'\x01');
  target_0200d78c_a7((void *)(arg2 + 0x24),slot_5,-1,arg3_00,0xa0,'\0','\0');
  return;
}
