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

struct Data_func_01ff8398_arg0 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_01ff842c_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u8 padding_10[4];
    u16 field_14;
    u8 padding_16[2];
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
};
struct Data_func_01ff89bc_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[4];
    u32 field_c;
    u8 padding_10[4];
    u16 field_14;
    u8 padding_16[2];
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
};
struct Data_func_01ff8a38_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u8 padding_16[2];
    s32 field_18;
    s32 field_1c;
    s32 field_20;
    s32 field_24;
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
struct Data_func_02008fac_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02008fe0_arg3 {
    u8 padding_0[10];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_func_02008fe0_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_func_0200910c_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_func_02009380_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_func_020094f0_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_func_0200967c_arg0 {
    u8 padding_0[10];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_func_0200aa2c_arg0_field1c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_0200aa2c_arg0_field24 {
    u8 padding_0[4];
    u16 field_4;
};
struct Data_func_0200aa2c_arg0_field3c {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_0200aa2c_arg0_field54_fieldc {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_0200aa2c_arg0_field54 {
    u8 padding_0[12];
    struct Data_func_0200aa2c_arg0_field54_fieldc * field_c;
};
struct Data_func_0200aa2c_arg0 {
    u8 padding_0[28];
    struct Data_func_0200aa2c_arg0_field1c * field_1c;
    u8 padding_20[4];
    struct Data_func_0200aa2c_arg0_field24 * field_24;
    u8 padding_28[4];
    u32 field_2c;
    u8 padding_30[12];
    struct Data_func_0200aa2c_arg0_field3c * field_3c;
    u8 padding_40[16];
    u32 field_50;
    struct Data_func_0200aa2c_arg0_field54 * field_54;
    u32 field_58;
    u8 padding_5c[28];
    s16 field_78;
};
struct Data_func_0200e4a4_arg0 {
    u8 padding_0[36];
    u32 field_24;
    u8 padding_28[4];
    u8 field_2c;
    u8 padding_2d[15];
    s16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[3];
    void * field_44;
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
struct Data_func_0200ea20_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_02011960_arg0_fielde4 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_02011960_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[220];
    struct Data_func_02011960_arg0_fielde4 * field_e4;
    u8 padding_e8[12];
    u32 field_f4;
    u8 padding_f8[72];
    s16 field_140;
    u8 padding_142[44];
    s16 field_16e;
};
struct Data_func_ov017_021ef030_arg0_field973c {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov017_021ef030_arg0 {
    u8 padding_0[9412];
    u8 field_24c4;
    u8 padding_24c5[111];
    u32 field_2534;
    u8 padding_2538[1664];
    u8 field_2bb8;
    u8 padding_2bb9[1347];
    u8 field_30fc;
    u8 padding_30fd[1115];
    u8 field_3558;
    u8 padding_3559[371];
    u8 field_36cc;
    u8 padding_36cd[1115];
    u8 field_3b28;
    u8 padding_3b29[3579];
    u8 field_4924;
    u8 padding_4925[2091];
    u8 field_5150;
    u8 padding_5151[2091];
    u8 field_597c;
    u8 padding_597d[975];
    u8 field_5d4c;
    u8 padding_5d4d[2091];
    u8 field_6578;
    u8 padding_6579[5415];
    u16 field_7aa0;
    u16 field_7aa2;
    u8 padding_7aa4[8];
    u8 field_7aac;
    u8 field_7aad;
    u8 padding_7aae[10];
    u8 field_7ab8;
    u8 padding_7ab9[367];
    u8 field_7c28;
    u8 padding_7c29[4323];
    u8 field_8d0c;
    u8 padding_8d0d[911];
    u32 field_909c;
    u8 padding_90a0[24];
    u8 field_90b8;
    u8 field_90b9;
    u8 padding_90ba[10];
    u8 field_90c4;
    u8 padding_90c5[15];
    s16 field_90d4;
    u8 padding_90d6[2];
    u8 field_90d8;
    u8 padding_90d9[7];
    u32 field_90e0;
    u8 padding_90e4[12];
    u32 field_90f0;
    u8 padding_90f4[72];
    u32 field_913c;
    s32 field_9140;
    u32 field_9144;
    s32 field_9148;
    u32 field_914c;
    s32 field_9150;
    u8 padding_9154[40];
    u32 field_917c;
    u8 padding_9180[12];
    u32 field_918c;
    u8 padding_9190[72];
    s16 field_91d8;
    u8 padding_91da[44];
    s16 field_9206;
    u8 padding_9208[1136];
    u8 field_9678;
    u8 field_9679;
    u8 padding_967a[10];
    u8 field_9684;
    u8 padding_9685[183];
    struct Data_func_ov017_021ef030_arg0_field973c * field_973c;
    u8 padding_9740[12];
    u32 field_974c;
    u8 padding_9750[72];
    s16 field_9798;
    u8 padding_979a[4874];
    u8 field_aaa4;
    u8 padding_aaa5[367];
    u8 field_ac14;
    u8 padding_ac15[367];
    u8 field_ad84;
    u8 padding_ad85[367];
    u8 field_aef4;
    u8 padding_aef5[367];
    u8 field_b064;
    u8 padding_b065[735];
    u8 field_b344;
    u8 padding_b345[1079];
    u16 field_b77c;
    u16 field_b77e;
    u8 padding_b780[8];
    u8 field_b788;
    u8 field_b789;
    u8 padding_b78a[354];
    u16 field_b8ec;
    u16 field_b8ee;
    u8 padding_b8f0[8];
    u8 field_b8f8;
    u8 field_b8f9;
    u8 padding_b8fa[354];
    u16 field_ba5c;
    u16 field_ba5e;
    u8 padding_ba60[8];
    u8 field_ba68;
    u8 field_ba69;
    u8 padding_ba6a[354];
    u16 field_bbcc;
    u16 field_bbce;
    u8 padding_bbd0[8];
    u8 field_bbd8;
    u8 field_bbd9;
    u8 padding_bbda[366];
    u8 field_bd48;
    u8 field_bd49;
    u8 padding_bd4a[9262];
    u8 field_e178;
    u8 field_e179;
    u8 padding_e17a[366];
    u8 field_e2e8;
    u8 field_e2e9;
    u8 padding_e2ea[3138];
    u32 field_ef2c;
    u8 padding_ef30[16];
    u8 field_ef40;
    u8 field_ef41;
    u8 padding_ef42[58];
    u32 field_ef7c;
    u32 field_ef80;
    u8 padding_ef84[8372];
    u8 field_11038;
    u8 field_11039;
    u8 padding_1103a[194];
    u32 field_110fc;
    u8 padding_11100[12];
    u32 field_1110c;
    u8 padding_11110[72];
    s16 field_11158;
    u8 padding_1115a[78];
    u8 field_111a8;
    u8 field_111a9;
    u8 padding_111aa[366];
    u8 field_11318;
    u8 field_11319;
    u8 padding_1131a[354];
    u16 field_1147c;
    u16 field_1147e;
    u8 padding_11480[8];
    u8 field_11488;
    u8 field_11489;
    u8 padding_1148a[286];
    s16 field_115a8;
    u8 padding_115aa[44534];
    u8 field_1c3a0;
    u8 field_1c3a1;
    u8 padding_1c3a2[366];
    u8 field_1c510;
    u8 field_1c511;
    u8 padding_1c512[2174];
    u32 field_1cd90;
    u8 padding_1cd94[8];
    u8 field_1cd9c;
    u8 padding_1cd9d[6];
    u8 field_1cda3;
    u8 padding_1cda4[4];
    u8 field_1cda8;
    u8 field_1cda9;
    u8 padding_1cdaa[37];
    u8 field_1cdcf;
    u8 padding_1cdd0[3956];
    u32 field_1dd44;
    u32 field_1dd48;
    u8 padding_1dd4c[8];
    u32 field_1dd54;
    u32 field_1dd58;
    u32 field_1dd5c;
    u32 field_1dd60;
    u8 padding_1dd64[52];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    s32 field_1dddc;
    s32 field_1dde0;
    u8 padding_1dde4[16];
    u32 field_1ddf4;
};
struct Data_func_ov017_021efc38_arg0 {
    u8 padding_0[9500];
    u32 field_251c;
    u8 padding_2520[20];
    u32 field_2534;
    u8 padding_2538[68];
    u32 field_257c;
    u8 padding_2580[8];
    u16 field_2588;
    u8 padding_258a[2];
    s32 field_258c;
    s32 field_2590;
    s32 field_2594;
    s32 field_2598;
    u8 padding_259c[112720];
    u8 field_1ddec;
    u8 padding_1dded[3];
    u32 field_1ddf0;
    u8 padding_1ddf4[12];
    u32 field_1de00;
    u8 padding_1de04[72];
    u32 field_1de4c;
};
struct Data_func_ov017_021f180c_arg0 {
    u8 padding_0[46984];
    u8 field_b788;
    u8 field_b789;
    u8 padding_b78a[366];
    u8 field_b8f8;
    u8 field_b8f9;
    u8 padding_b8fa[366];
    u8 field_ba68;
    u8 field_ba69;
    u8 padding_ba6a[366];
    u8 field_bbd8;
    u8 field_bbd9;
    u8 padding_bbda[74098];
    u32 field_1dd4c;
    u32 field_1dd50;
    u32 field_1dd54;
    u32 field_1dd58;
    u32 field_1dd5c;
    u32 field_1dd60;
    s32 field_1dd64;
    s32 field_1dd68;
    u8 padding_1dd6c[8];
    u32 field_1dd74;
    u32 field_1dd78;
    u8 padding_1dd7c[28];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    s32 field_1dddc;
    s32 field_1dde0;
};
struct Data_func_ov017_021f2d0c_arg0 {
    u8 padding_0[10838];
    u16 field_2a56;
    u16 field_2a58;
    u16 field_2a5a;
    u8 padding_2a5c[28];
    u32 field_2a78;
    u16 field_2a7c;
    u8 padding_2a7e[100];
    u16 field_2ae2;
    u16 field_2ae4;
    u16 field_2ae6;
    u8 padding_2ae8[36000];
    u8 field_b788;
    u8 padding_b789[367];
    u8 field_b8f8;
    u8 padding_b8f9[367];
    u8 field_ba68;
    u8 padding_ba69[367];
    u8 field_bbd8;
    u8 padding_bbd9[70083];
    u8 field_1cd9c;
    u8 padding_1cd9d[4007];
    s32 field_1dd44;
    s32 field_1dd48;
    u8 padding_1dd4c[16];
    u32 field_1dd5c;
    u32 field_1dd60;
    u8 padding_1dd64[52];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    s32 field_1dddc;
    s32 field_1dde0;
};
struct Data_func_ov017_021f33b0_arg0 {
    u8 padding_0[118172];
    u8 field_1cd9c;
    u8 padding_1cd9d[8];
    u8 field_1cda5;
    u8 padding_1cda6[4062];
    s32 field_1dd84;
};
struct Data_func_ov017_021f35e0_arg0 {
    u8 padding_0[31392];
    u16 field_7aa0;
    u16 field_7aa2;
    u8 padding_7aa4[8];
    u8 field_7aac;
    u8 field_7aad;
    u8 padding_7aae[90950];
    u32 field_1ddf4;
};
struct Data_func_ov017_021f3ae8_arg0_field110fc {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov017_021f3ae8_arg0 {
    u8 padding_0[61228];
    u32 field_ef2c;
    u8 padding_ef30[16];
    u8 field_ef40;
    u8 field_ef41;
    u8 padding_ef42[58];
    u32 field_ef7c;
    u32 field_ef80;
    u8 padding_ef84[8372];
    u8 field_11038;
    u8 field_11039;
    u8 padding_1103a[194];
    struct Data_func_ov017_021f3ae8_arg0_field110fc * field_110fc;
    u8 padding_11100[12];
    u32 field_1110c;
    u8 padding_11110[72];
    s16 field_11158;
    u8 padding_1115a[78];
    u8 field_111a8;
    u8 field_111a9;
    u8 padding_111aa[366];
    u8 field_11318;
    u8 field_11319;
    u8 padding_1131a[354];
    s16 field_1147c;
    s16 field_1147e;
    u8 padding_11480[8];
    u8 field_11488;
    u8 field_11489;
    u8 padding_1148a[22];
    s16 field_114a0;
    s16 field_114a2;
    u8 padding_114a4[12];
    u32 field_114b0;
    u8 padding_114b4[152];
    u32 field_1154c;
    u8 padding_11550[12];
    u32 field_1155c;
    u8 padding_11560[72];
    s16 field_115a8;
    u8 padding_115aa[47078];
    u32 field_1cd90;
    u8 padding_1cd94[8];
    u8 field_1cd9c;
    u8 padding_1cd9d[11];
    u8 field_1cda8;
    u8 field_1cda9;
};
struct Data_func_ov017_021f5e64_arg0 {
    u8 padding_0[122244];
    s32 field_1dd84;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_02202c10;
extern s16 target_021a2b78;
extern s32 target_021a2c94;
extern struct Data_func_02008e20_arg0 target_021a0ae4;
extern struct Data_func_02008fe0_arg0 target_021a0ad0;
extern u32 target_021a2bb4;
extern u8 target_022052c4;
s32 target_01ff8a38(struct Data_func_01ff8a38_arg0 *, s32, s32);
s32 target_0200967c(struct Data_func_0200967c_arg0 *, u32, u32);
s32 target_021e3080(void *);
s32 target_021f5e64(struct Data_func_ov017_021f5e64_arg0 *);
u8 * target_020b3f68(s32, s32);
u8 target_0202ccb8(s32, s32, s32, s32);
void target_01ff8398(struct Data_func_01ff8398_arg0 *, s32);
void target_01ff842c(struct Data_func_01ff842c_arg0 *, s32, s32, u32, u32, s32);
void target_01ff89bc(struct Data_func_01ff89bc_arg0 *, s32, s32, u8);
void target_0200136c(u8 *);
void target_02008e20(struct Data_func_02008e20_arg0 *, u16);
void target_02008fac(struct Data_func_02008fac_arg0 *, s32, struct Data_func_02008fac_arg2 *);
void target_02008fe0(struct Data_func_02008fe0_arg0 *, s32, s32, struct Data_func_02008fe0_arg3 *);
void target_0200910c(struct Data_func_0200910c_arg0 *, u32, u32, s32, s32, void *);
void target_02009380(struct Data_func_02009380_arg0 *, M2C_UNK *, s32, s32);
void target_020094f0(struct Data_func_020094f0_arg0 *, u16, s32, s32);
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_0200e4a4(struct Data_func_0200e4a4_arg0 *);
void target_0200ea20(struct Data_func_0200ea20_arg0 *, s32);
void target_02011960(struct Data_func_02011960_arg0 *, s32, s32);
void target_021e4664(s32 *, s32, s32);
void target_021f35e0(struct Data_func_ov017_021f35e0_arg0 *);
void target_021f3ae8(struct Data_func_ov017_021f3ae8_arg0 *, s32);

void ov017_021ef030_usa_paired_context_v0(struct Data_func_ov017_021ef030_arg0 *arg0) {
    s32 value1=target_021a2c94;

    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r1;
    s32 temp_r2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5_2;
    s32 temp_r7;
    s32 temp_r8;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r1_4;
    s32 var_r1_5;
    s32 var_r1_6;
    s32 var_r1_7;
    s32 var_r1_8;
    s32 var_r1_9;
    s32 var_r2;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r8;
    s32 var_r9;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r9;
    u8 temp_r2_2;

    temp_r8 = arg0->field_1dde0;
    temp_r9 = arg0->field_1dd98;
    temp_r5 = arg0->field_1dd60;
    temp_r7 = arg0->field_1dddc;
    temp_r3 = (arg0->field_1dd58 - temp_r5) + target_020b3f68(temp_r8 << 0xC, (s32) temp_r9);
    temp_r4 = temp_r3 + (temp_r3 >> 0x1F);
    temp_r6 = arg0->field_1dd5c;
    temp_r2 = temp_r5 * temp_r9;
    temp_r3_2 = (arg0->field_1dd54 - temp_r6) + target_020b3f68(temp_r7 << 0xC, (s32) temp_r9);
    temp_r1 = temp_r6 * temp_r9;
    if (temp_r8 < (s32) ((s32) (temp_r2 + ((u32) (temp_r2 >> 0xB) >> 0x14)) >> 0xC)) {
        var_r8 = 1;
    } else {
        var_r8 = 0;
    }
    temp_r5_2 = temp_r3_2 + (temp_r3_2 >> 0x1F);
    if (temp_r7 < (s32) ((s32) (temp_r1 + ((u32) (temp_r1 >> 0xB) >> 0x14)) >> 0xC)) {
        var_r9 = 1;
    } else {
        var_r9 = 0;
    }
    var_r7 = 0;
    do {
        target_0200ea20((struct Data_func_0200ea20_arg0 *) ((var_r7 * 0x174) + (s32) (&arg0->padding_0[0x74] + 0x2C00)), 1);
        var_r7 += 1;
    } while (var_r7 < 0xA);
    var_r7_2 = 0;
    do {
        target_0200ea20((struct Data_func_0200ea20_arg0 *) ((var_r7_2 * 0x170) + (s32) (&arg0->padding_0[0x328] + 0x8C00)), 1);
        var_r7_2 += 1;
    } while (var_r7_2 < 0x20);
    if ((var_r8 != 0) && (M2C_FIELD(arg0, s32 *, 0x1DD68) != (temp_r4 >> 1))) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x368] + 0xB400), var_r1);
    if ((var_r8 != 0) && (M2C_FIELD(arg0, s32 *, 0x1DD68) != (arg0->field_1dd58 - (temp_r4 >> 1)))) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0xD8] + 0xB800), var_r1_2);
    if ((var_r9 != 0) && (M2C_FIELD(arg0, s32 *, 0x1DD64) != (arg0->field_1dd54 - (temp_r5_2 >> 1)))) {
        var_r1_3 = 1;
    } else {
        var_r1_3 = 0;
    }
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x3B8] + 0xB800), var_r1_3);
    if ((var_r9 != 0) && (M2C_FIELD(arg0, s32 *, 0x1DD64) != (temp_r5_2 >> 1))) {
        var_r1_4 = 1;
    } else {
        var_r1_4 = 0;
    }
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x248] + 0xB800), var_r1_4);
    arg0->field_b77c = arg0->field_1dd44 + 0x80;
    temp_r0 = arg0->field_1dde0;
    arg0->field_b77e = (0x62 - ((s32) (temp_r0 + ((u32) temp_r0 >> 0x1F)) >> 1)) + arg0->field_1dd48;
    arg0->field_b8ec = arg0->field_1dd44 + 0x80;
    temp_r0_2 = arg0->field_1dde0;
    arg0->field_b8ee = ((s32) (temp_r0_2 + ((u32) temp_r0_2 >> 0x1F)) >> 1) + 0x5E + arg0->field_1dd48;
    temp_r0_3 = arg0->field_1dddc;
    arg0->field_ba5c = (0x82 - ((s32) (temp_r0_3 + ((u32) temp_r0_3 >> 0x1F)) >> 1)) + arg0->field_1dd44;
    arg0->field_ba5e = arg0->field_1dd48 + 0x60;
    temp_r0_4 = arg0->field_1dddc;
    arg0->field_bbcc = ((s32) (temp_r0_4 + ((u32) temp_r0_4 >> 0x1F)) >> 1) + 0x7E + arg0->field_1dd44;
    arg0->field_bbce = arg0->field_1dd48 + 0x60;
    if (arg0->field_24c4 == 0) {
        var_r1_5 = 1;
    } else {
        var_r1_5 = 0;
    }
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x98] + 0x9000), var_r1_5);
    if (arg0->field_1cdcf != 0) {
        if (arg0->field_1cda3 == 0) {
            target_0200e4a4((struct Data_func_0200e4a4_arg0 *) (&arg0->padding_0[0x98] + 0x9000));
        }
        target_02011960((struct Data_func_02011960_arg0 *) (&arg0->padding_0[0x98] + 0x9000), 1, 0);
    }
    if (value1 == 1) {
        var_r1_6 = 1;
    } else {
        var_r1_6 = 0;
    }
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x128] + 0xBC00), var_r1_6);
    target_021f35e0((struct Data_func_ov017_021f35e0_arg0 *) arg0);
    var_r1_7 = 1;
    if ((value1 != 1) && (value1 != 4)) {
        var_r1_7 = 0;
    }
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x380] + 0x1C000), var_r1_7);
    if (value1 == 4) {
        var_r1_8 = 1;
    } else {
        var_r1_8 = 0;
    }
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x4F0] + 0x1C000), var_r1_8);
    arg0->field_2bb8 = (arg0->field_2bb8 & ~1) | 1;
    arg0->field_3558 = (arg0->field_3558 & ~1) | 1;
    arg0->field_30fc = (arg0->field_30fc & ~1) | 1;
    var_r0 = 0;
    arg0->field_36cc = (arg0->field_36cc & ~1) | 1;
    arg0->field_3b28 &= ~1;
    arg0->field_4924 &= ~1;
    arg0->field_5150 &= ~1;
    arg0->field_597c &= ~1;
    arg0->field_5d4c &= ~1;
    arg0->field_6578 = (arg0->field_6578 & ~1) | 1;
    arg0->field_7ab8 = (arg0->field_7ab8 & ~1) | 1;
    arg0->field_7c28 &= ~1;
    arg0->field_8d0c &= ~1;
    do {
        temp_r4_2 = (var_r0 * 0x170) + (s32) (&arg0->padding_0[0x328] + 0x8C00);
        temp_r2_2 = M2C_FIELD(temp_r4_2, u8 *, 0x2C);
        var_r0 += 1;
        M2C_FIELD(temp_r4_2, s8 *, 0x2C) = (s8) (temp_r2_2 & ~1);
    } while (var_r0 < 0x20);
    if ((arg0->field_1cdcf == 0) || (arg0->field_1cda3 != 0)) {
        arg0->field_90c4 = (arg0->field_90c4 & ~1) | 1;
    }
    arg0->field_ad84 = (arg0->field_ad84 & ~1) | 1;
    arg0->field_aaa4 = (arg0->field_aaa4 & ~1) | 1;
    arg0->field_ac14 = (arg0->field_ac14 & ~1) | 1;
    if (target_021e3080(arg0) == 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    arg0->field_aef4 = (arg0->field_aef4 & ~1) | (var_r0_2 & 1);
    arg0->field_b064 = (arg0->field_b064 & ~1) | (target_021e3080(arg0) & 1);
    arg0->field_b344 = (arg0->field_b344 & ~1) | 1;
    if (arg0->field_1cd9c == 0) {
        var_r1_9 = 1;
        if ((value1 != 2) && (value1 != 5)) {
            var_r1_9 = 0;
        }
        if (var_r1_9 != 0) {
            var_r2 = 1;
        } else {
            var_r2 = 2;
        }
        if ((u32) target_021a2bb4 >= (u32) (((u32) arg0->field_2534 >> 1) - var_r2)) {
            target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x258] + 0x9400), 1);
            target_0200aa2c((struct Data_func_0200aa2c_arg0 *) (&arg0->padding_0[0x720] + 0x9000), 0x5F);
            arg0->field_9678 &= ~0x80;
            arg0->field_9684 = (arg0->field_9684 & ~1) | 1;
        } else {
            goto block_59;
        }
    } else {
block_59:
        arg0->field_9684 &= ~1;
    }
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x2C8] + 0xE000), 0);
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x158] + 0xE000), 0);
    target_021f3ae8((struct Data_func_ov017_021f3ae8_arg0 *) arg0, 0);
}
