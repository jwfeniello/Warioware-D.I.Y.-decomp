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

struct Data_func_020059b4_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_func_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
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
struct Data_func_02039864_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[34];
    u16 field_e4e;
    u8 padding_e50[120];
    u32 field_ec8;
    u32 field_ecc;
};
struct Data_func_02039d3c_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
};
struct Data_func_ov019_021e31d0_arg0 {
    u8 padding_0[10768];
    u8 field_2a10;
    u8 padding_2a11[11255];
    u8 field_5608;
    u8 padding_5609[6319];
    u8 field_6eb8;
    u8 padding_6eb9[3375];
    u8 field_7be8;
    u8 padding_7be9[11823];
    u8 field_aa18;
    u8 padding_aa19[29319];
    u8 field_11ca0;
    u8 padding_11ca1[11103];
    u8 field_14800;
    u8 padding_14801[3159];
    u8 field_15458;
    u8 padding_15459[4999];
    u8 field_167e0;
    u8 padding_167e1[4263];
    u8 field_17888;
    u8 padding_17889[2055];
    u8 field_18090;
    u8 padding_18091[13479];
    u8 field_1b538;
    u8 padding_1b539[14543];
    u8 field_1ee08;
    u8 padding_1ee09[1879];
    u8 field_1f560;
    u8 padding_1f561[8287];
    u8 field_215c0;
};
struct Data_func_ov019_021e4714_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[31779];
    u32 field_7c7c;
    u32 field_7c80;
    u8 padding_7c84[146092];
    s32 field_2b730;
    u8 padding_2b734[56];
    u32 field_2b76c;
    u8 padding_2b770[164];
    u32 field_2b814;
    u8 padding_2b818[56];
    u32 field_2b850;
    u8 padding_2b854[4];
    u32 field_2b858;
};
struct Data_func_ov019_021e630c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177879];
    u32 field_2b730;
    u8 padding_2b734[180];
    u32 field_2b7e8;
    u32 field_2b7ec;
};
struct Data_func_ov019_021e74ec_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[147];
    u32 field_ec;
    u32 field_f0;
    u8 padding_f4[177724];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[120];
    s32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 field_2b7f1;
    u8 padding_2b7f2[34];
    u32 field_2b814;
    u8 padding_2b818[20];
    u8 field_2b82c;
};
struct Data_func_ov019_021e7da8_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[16427];
    u8 field_4084;
    u8 padding_4085[367];
    u8 field_41f4;
    u8 padding_41f5[735];
    u8 field_44d4;
    u8 padding_44d5[43271];
    u8 field_eddc;
    u8 padding_eddd[367];
    u8 field_ef4c;
    u8 padding_ef4d[116707];
    u32 field_2b730;
    u8 padding_2b734[180];
    u32 field_2b7e8;
    u32 field_2b7ec;
};
struct Data_func_ov019_021e845c_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u8 padding_2b76c[168];
    u32 field_2b814;
    u8 padding_2b818[425];
    u8 field_2b9c1;
};
struct Data_func_ov019_021e845c_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov019_021e88ec_arg0 {
    u8 padding_0[177968];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
};
struct Data_func_ov019_021e88ec_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov019_021e94c8_arg0 {
    u8 padding_0[87154];
    u16 field_15472;
    u8 padding_15474[90812];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[152];
    s32 field_2b808;
    u8 padding_2b80c[68];
    u32 field_2b850;
    u8 padding_2b854[4];
    u32 field_2b858;
    u32 field_2b85c;
    u32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
};
struct Data_func_ov019_021e9948_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[16427];
    u8 field_4084;
    u8 padding_4085[367];
    u8 field_41f4;
    u8 padding_41f5[367];
    u8 field_4364;
    u8 padding_4365[367];
    u8 field_44d4;
    u8 padding_44d5[160347];
    u32 field_2b730;
};
struct Data_func_ov019_021efec4_arg0 {
    u8 padding_0[55684];
    u32 field_d984;
    u32 field_d988;
    u8 padding_d98c[122504];
    u32 field_2b814;
};
struct Data_func_ov019_021f1b0c_arg0 {
    u8 padding_0[9476];
    u32 field_2504;
    u8 padding_2508[116];
    u32 field_257c;
    u8 padding_2580[62122];
    u16 field_1182a;
    u8 padding_1182c[106244];
    u32 field_2b730;
    u8 padding_2b734[56];
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u8 padding_2b7ec[7];
    u8 field_2b7f3;
    u8 padding_2b7f4[100];
    u32 field_2b858;
    u32 field_2b85c;
    s32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
};
struct Data_func_ov019_021f33e4_arg0 {
    u8 padding_0[9476];
    u32 field_2504;
    u8 padding_2508[116];
    u32 field_257c;
    u8 padding_2580[62122];
    u16 field_1182a;
    u8 padding_1182c[106244];
    u32 field_2b730;
    u8 padding_2b734[292];
    u32 field_2b858;
    u32 field_2b85c;
    s32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
};
struct Data_func_ov019_021f697c_arg0 {
    u8 padding_0[9636];
    u32 field_25a4;
    u32 field_25a8;
};
struct Data_func_ov019_021f6a54_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
};
struct Data_func_ov019_021fab54_arg0 {
    u8 padding_0[11732];
    u8 field_2dd4;
    u8 padding_2dd5[166291];
    u32 field_2b768;
    s32 field_2b76c;
};
struct Data_func_ov019_021fae68_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[152];
    s32 field_2b808;
};
struct Data_func_ov019_021fbc8c_arg0 {
    u8 padding_0[12100];
    u8 field_2f44;
    u8 padding_2f45[60775];
    u8 field_11cac;
    u8 padding_11cad[47];
    u32 field_11cdc;
    u32 field_11ce0;
    u8 padding_11ce4[2356];
    u8 field_12618;
    u8 padding_12619[379];
    u8 field_12794;
    u8 padding_12795[3591];
    u32 field_1359c;
    u32 field_135a0;
    u32 field_135a4;
    u32 field_135a8;
    u8 padding_135ac[16];
    u32 field_135bc;
    u32 field_135c0;
    u32 field_135c4;
    u32 field_135c8;
    u8 padding_135cc[2160];
    u32 field_13e3c;
    u32 field_13e40;
    u32 field_13e44;
    u32 field_13e48;
    u8 padding_13e4c[16];
    u32 field_13e5c;
    u32 field_13e60;
    u32 field_13e64;
    u32 field_13e68;
    u8 padding_13e6c[96748];
    u32 field_2b858;
    u8 padding_2b85c[4];
    u32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
    u8 padding_2b86c[4];
    u32 field_2b870;
};
struct Data_func_ov019_021fc764_arg0 {
    u8 padding_0[72876];
    u8 field_11cac;
    u8 padding_11cad[2791];
    u8 field_12794;
    u8 padding_12795[102595];
    u32 field_2b858;
    u32 field_2b85c;
};
struct Data_func_ov019_021fccf0_arg0 {
    u8 padding_0[11732];
    u8 field_2dd4;
    u8 padding_2dd5[166295];
    s32 field_2b76c;
};
struct Data_func_ov019_021fd060_arg0 {
    u8 padding_0[178028];
    u32 field_2b76c;
    u8 padding_2b770[152];
    s32 field_2b808;
};
struct Data_func_ov019_021fd344_arg0 {
    u8 padding_0[60892];
    u8 field_eddc;
    u8 padding_eddd[367];
    u8 field_ef4c;
    u8 padding_ef4d[367];
    u8 field_f0bc;
};
struct Data_func_ov019_021fd4e8_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u32 field_2b76c;
};
struct Data_func_ov019_021fd558_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u32 field_2b76c;
};
struct Data_func_ov019_021fd5b0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177879];
    u32 field_2b730;
    u8 padding_2b734[16];
    u32 field_2b744;
    u8 padding_2b748[204];
    u32 field_2b814;
};
struct Data_func_ov019_02201864_arg0 {
    u8 padding_0[177968];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[192];
    u8 field_2b82c;
};
struct Data_func_ov019_02203014_arg0 {
    u8 padding_0[178268];
    u32 field_2b85c;
};
struct Data_func_ov019_02203014_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_022030bc_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_02203174_arg0 {
    u8 padding_0[178268];
    u32 field_2b85c;
};
struct Data_func_ov019_02203174_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_0220323c_arg0 {
    u8 padding_0[178268];
    u32 field_2b85c;
};
struct Data_func_ov019_0220323c_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_02203568_arg0 {
    u8 padding_0[55684];
    u32 field_d984;
    u32 field_d988;
};
struct Data_func_ov019_02203634_arg0 {
    u8 padding_0[178260];
    u8 field_2b854;
};
struct Data_func_ov019_0220421c_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[135];
    u32 field_ecb4;
    u32 field_ecb8;
};
struct Data_func_ov019_02204278_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[135];
    u32 field_ecb4;
    u32 field_ecb8;
};
struct Data_func_ov019_022059e8_arg0 {
    u8 padding_0[177968];
    u32 field_2b730;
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
extern M2C_UNK target_0220b5e0;
extern s32 target_021a2760;
extern s32 target_021cb850;
extern struct Data_func_020059b4_arg0 target_020c97d8;
s16 target_02203634();
s32 target_0202dde8();
s32 target_0202de40();
s32 target_02030a34();
s32 target_02030ad8();
s32 target_02031458();
s32 target_021f1b0c();
s32 target_022063dc();
s32 target_02206698();
s8 * target_0200c3cc();
u16 * target_020059b4();
u32 target_0202d690();
u32 target_021e389c();
u32 target_021fd344();
void * target_022059e8();
void target_02005ba4();
void target_02005be0();
void target_0200ea20();
void target_0200ee2c();
void target_0200ee5c();
void target_0200ef78();
void target_0200f084();
void target_0200f144();
void target_0200f274();
void target_0202d610();
void target_0202d684();
void target_0202dc20();
void target_0202dd00();
void target_02030520();
void target_0203064c();
void target_02030708();
void target_02030784();
void target_02037bd4();
void target_02038290();
void target_020388fc();
void target_02039864();
void target_02039d3c();
void target_0208c230();
void target_021e31d0();
void target_021e4714();
void target_021e93b8();
void target_021efec4();
void target_021f33e4();
void target_021f697c();
void target_021f6a54();
void target_021f7188();
void target_021f7d38();
void target_021f84ec();
void target_021fab54();
void target_021fae68();
void target_021fbc8c();
void target_021fc764();
void target_021fccf0();
void target_021fd060();
void target_021fd270();
void target_021fd4e8();
void target_021fd558();
void target_021fd5b0();
void target_02201864();
void target_02202f80();
void target_02203014();
void target_022030bc();
void target_02203174();
void target_0220323c();
void target_02203568();
void target_022036c0();
void target_0220421c();
void target_02204278();
void target_02204444();

void ov019_021e9948_usa_point_update(struct Data_func_ov019_021e9948_arg0 *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    struct Data_func_ov019_02203014_arg1 *temp_r0;
    u32 temp_r0_2;

    target_021e31d0((struct Data_func_ov019_021e31d0_arg0 *) arg0, 0);
    target_021fd4e8((struct Data_func_ov019_021fd4e8_arg0 *) arg0);
    arg0->field_58 |= 0x80;
    temp_r0 = target_022059e8((struct Data_func_ov019_022059e8_arg0 *) arg0);
    if (temp_r0 != NULL) {
        target_02203014((struct Data_func_ov019_02203014_arg0 *) arg0, temp_r0);
        {
            struct Point { s32 x, y; } point;
            point.x = M2C_FIELD(&target_0220b5e0, u32 *, 0x650);
            point.y = M2C_FIELD(&target_0220b5e0, s32 *, 0x654) - 0x70;
            *(struct Point *)&(temp_r0->field_b4) = point;
        }
    }
    target_0200ee2c((struct Data_func_0200ee2c_arg0 *) (&arg0->padding_59[0x2B] + 0xC00), 0);
    target_0220421c((struct Data_func_ov019_0220421c_arg0 *) arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    if (arg0->field_2b730 != 0x44) {
        target_021fd344((struct Data_func_ov019_021fd344_arg0 *) arg0);
    }
    arg0->field_4084 &= ~1;
    arg0->field_41f4 &= ~1;
    arg0->field_4364 &= ~1;
    arg0->field_44d4 &= ~1;
    target_022036c0(arg0);
    target_021fc764((struct Data_func_ov019_021fc764_arg0 *) arg0);
}
