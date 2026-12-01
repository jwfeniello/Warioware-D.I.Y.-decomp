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
struct Data_func_02008e20_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_func_02009380_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[6];
    u16 field_e;
};
struct Data_func_0200c034_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_func_0200c05c_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_0200c084_arg0 {
    u32 field_0;
    u32 field_4;
};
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
struct Data_func_ov017_021f944c_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[60379];
    u32 field_f88c;
    u32 field_f890;
    u8 padding_f894[824];
    u32 field_fbcc;
    u32 field_fbd0;
};
struct Data_func_ov017_021f9d54_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov017_021f9f10_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[147];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[64220];
    u32 field_fbd0;
};
struct Data_func_ov017_021f9fa8_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[63539];
    u32 field_f88c;
    u32 field_f890;
};
struct Data_func_ov017_021fa240_arg0 {
    u8 padding_0[64468];
    u32 field_fbd4;
};
struct Data_func_ov017_021fa240_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov017_021fa5a0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[147];
    u32 field_ec;
    u32 field_f0;
};
struct Data_func_ov017_021faa70_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[147];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[36168];
    u32 field_8e3c;
    u32 field_8e40;
};
struct Data_func_ov017_021fab40_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[147];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[36168];
    u32 field_8e3c;
    u32 field_8e40;
};
struct Data_func_ov017_021fae0c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[64375];
    u32 field_fbd0;
    u32 field_fbd4;
};
struct Data_func_ov017_021fb010_arg0 {
    u8 padding_0[36376];
    s16 field_8e18;
    s16 field_8e1a;
    u8 padding_8e1c[27248];
    u32 field_f88c;
    u32 field_f890;
    u8 padding_f894[828];
    u32 field_fbd0;
};
struct Data_func_ov017_021fb584_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[147];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[64208];
    u32 field_fbc4;
    u8 padding_fbc8[8];
    u32 field_fbd0;
};
struct Data_func_ov017_021fb6a8_arg0 {
    u8 padding_0[68];
    s32 field_44;
    u8 padding_48[76];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[80];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[64208];
    u32 field_fbc4;
    u8 padding_fbc8[8];
    u32 field_fbd0;
};
struct Data_func_ov017_021fbb44_arg0 {
    u8 padding_0[64652];
    u32 field_fc8c;
    u32 field_fc90;
};
struct Data_func_ov017_021fdd2c_arg0 {
    u8 padding_0[64464];
    u32 field_fbd0;
    u32 field_fbd4;
};
struct Data_func_ov017_021fde64_arg0 {
    u8 padding_0[36376];
    s16 field_8e18;
    s16 field_8e1a;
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
struct Data_func_ov017_021feef0_arg0 {
    u8 padding_0[64460];
    u32 field_fbcc;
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02205524;
extern s32 target_021a2760;
extern s32 target_021a2ba4;
extern s32 target_021a2c64;
extern s32 target_021cb850;
extern s32 target_02206ca4;
extern s32 target_02206dac;
extern struct Data_func_02008e20_arg0 target_021a0b0c;
extern struct Data_func_02009380_arg0 target_021a0ad0;
extern u32 target_021a2ba0;
s32 target_0202f5e8();
s32 target_0203039c();
s32 target_02030f94();
s32 target_02031018();
s32 target_02031408();
s32 target_02031458();
s8 * target_0200c084();
s8 * target_0200c3cc();
u16 target_02031200();
u16 target_0203127c();
u16 target_0203135c();
u8 target_02030fec();
void * target_0200c05c();
void target_0200136c();
void target_02005ba4();
void target_02005be0();
void target_02008e20();
void target_02009380();
void target_0200c034();
void target_0200c250();
void target_0200e4a4();
void target_0200ea20();
void target_0200ee2c();
void target_0200ee5c();
void target_0200f084();
void target_0200f144();
void target_0200f274();
void target_02012198();
void target_02037bd4();
void target_02038290();
void target_02038b48();
void target_021fdd2c();
void target_021fde64();
void target_021fe09c();
void target_021fe5a8();
void target_021fe9f0();
void target_021feef0();
void target_021ff414();
void target_021ff4e0();

void ov017_021f9f10_usa_point_update(struct Data_func_ov017_021f9f10_arg0 *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    u32 temp_r0;

    arg0->field_58 |= 0x80;
    outgoing_0 = 0;
    target_02037bd4(arg0, (void *) arg1, 0U, 1, outgoing_0);
    target_0200ee5c((struct Data_func_0200ee5c_arg0 *) (&arg0->padding_59[0x2B] + 0xC00), 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    target_0200ee2c((struct Data_func_0200ee2c_arg0 *) (&arg0->padding_f4[0x1DC] + 0x3000), 0);
    arg0->field_fbd0 = -1U;
    target_0200f274(&arg0->padding_0[0x38], 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_02205524, u32 *, 0x218);
        point.y = M2C_FIELD(&target_02205524, s32 *, 0x21C) - 0x70;
        *(struct Point *)&(arg0->field_ec) = point;
    }
}
