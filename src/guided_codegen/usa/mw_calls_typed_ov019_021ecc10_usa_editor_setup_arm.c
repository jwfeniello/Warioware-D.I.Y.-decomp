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

struct Data_func_02001c50_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
};
struct Data_func_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_func_0200d49c_arg0 {
    u8 padding_0[8];
    u8 field_8;
};
struct Data_func_0200ea20_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_0200ef44_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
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
struct Data_func_ov019_021ecc10_arg0 {
    u8 padding_0[62412];
    u32 field_f3cc;
    u32 field_f3d0;
    u8 padding_f3d4[1136];
    u32 field_f844;
    u32 field_f848;
    u8 padding_f84c[6136];
    u32 field_11044;
    u32 field_11048;
    u8 padding_1104c[108260];
    u32 field_2b730;
};
struct Data_func_ov019_021ecc10_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_021f7418_arg0 {
    u8 padding_0[61628];
    u8 field_f0bc;
};
struct Data_func_ov019_021f7470_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
    u8 padding_ef4d[116891];
    u32 field_2b7e8;
};
struct Data_func_ov019_021f750c_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
    u8 padding_ef4d[116895];
    u32 field_2b7ec;
};
struct Data_func_ov019_021f75ac_arg0 {
    u8 padding_0[60892];
    u8 field_eddc;
    u8 padding_eddd[117263];
    u32 field_2b7ec;
};
struct Data_func_ov019_021f76dc_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
};
struct Data_func_ov019_021fdb88_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177935];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[132];
    u32 field_2b7f4;
    u32 field_2b7f8;
    u32 field_2b7fc;
    u16 field_2b800;
    u16 field_2b802;
    u8 padding_2b804[4];
    u32 field_2b808;
    u8 padding_2b80c[8];
    u32 field_2b814;
    u8 padding_2b818[56];
    u32 field_2b850;
};
struct Data_func_ov019_021fe0d0_arg0 {
    u8 padding_0[93448];
    u8 field_16d08;
    u8 padding_16d09[735];
    u8 field_16fe8;
    u8 padding_16fe9[83783];
    s32 field_2b730;
    u8 padding_2b734[180];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[25];
    u32 field_2b80c;
    u8 padding_2b810[30];
    u16 field_2b82e;
    u16 field_2b830;
};
struct Data_func_ov019_021feafc_arg0 {
    u8 padding_0[96608];
    u8 field_17960;
    u8 padding_17961[367];
    u8 field_17ad0;
    u8 padding_17ad1[80991];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[124];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[29];
    s32 field_2b810;
    u8 padding_2b814[26];
    u16 field_2b82e;
    u16 field_2b830;
};
struct Data_func_ov019_021ffe5c_arg0 {
    u8 padding_0[177968];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[124];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 field_2b7f1;
    u8 field_2b7f2;
    u8 padding_2b7f3[33];
    u32 field_2b814;
};
struct Data_func_ov019_0220044c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[60371];
    u8 field_ec2c;
    u8 padding_ec2d[117507];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[124];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[5];
    u32 field_2b7f8;
    u32 field_2b7fc;
    u8 padding_2b800[20];
    u32 field_2b814;
    s32 field_2b818;
    u8 padding_2b81c[18];
    u16 field_2b82e;
    u16 field_2b830;
};
struct Data_func_ov019_02200694_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[60371];
    u8 field_ec2c;
    u8 padding_ec2d[117563];
    u32 field_2b768;
    u8 padding_2b76c[128];
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[1];
    u32 field_2b7f4;
    u32 field_2b7f8;
    u32 field_2b7fc;
    u8 padding_2b800[20];
    u32 field_2b814;
    u32 field_2b818;
    u8 padding_2b81c[18];
    u16 field_2b82e;
    u16 field_2b830;
};
struct Data_func_ov019_022008d0_arg0 {
    u8 padding_0[14308];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[111275];
    u8 field_1eee0;
    u8 padding_1eee1[1103];
    u8 field_1f330;
    u8 padding_1f331[83];
    u32 field_1f384;
    u32 field_1f388;
    u8 padding_1f38c[188];
    u8 field_1f448;
    u8 padding_1f449[179];
    u16 field_1f4fc;
    u8 padding_1f4fe[10];
    u32 field_1f508;
    u8 padding_1f50c[49700];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[124];
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[1];
    u32 field_2b7f4;
    u8 padding_2b7f8[16];
    u32 field_2b808;
    u8 padding_2b80c[28];
    u32 field_2b828;
    u8 padding_2b82c[2];
    s16 field_2b82e;
    s16 field_2b830;
    u8 padding_2b832[366];
    u32 field_2b9a0;
};
struct Data_func_ov019_02201284_arg0 {
    u8 padding_0[128568];
    u8 field_1f638;
    u8 padding_1f639[49399];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[21];
    u32 field_2b808;
    u8 padding_2b80c[28];
    u32 field_2b828;
    u8 field_2b82c;
    u8 padding_2b82d[1];
    u16 field_2b82e;
    u16 field_2b830;
    u16 field_2b832;
    u16 field_2b834;
    u8 padding_2b836[8];
    u8 field_2b83e;
    u8 padding_2b83f[353];
    u32 field_2b9a0;
};
struct Data_func_ov019_0220197c_arg0 {
    u8 padding_0[117512];
    u8 field_1cb08;
    u8 padding_1cb09[4111];
    u8 field_1db18;
    u8 padding_1db19[367];
    u8 field_1dc88;
    u8 padding_1dc89[56031];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u8 padding_2b7ec[4];
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[21];
    u32 field_2b808;
    u8 padding_2b80c[34];
    s16 field_2b82e;
    u8 padding_2b830[2];
    s16 field_2b832;
};
struct Data_func_ov019_02201c10_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u8 padding_2b76c[128];
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[41];
    u32 field_2b81c;
};
struct Data_func_ov019_02201d1c_arg0 {
    u8 padding_0[177968];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[128];
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[45];
    u32 field_2b820;
    u8 padding_2b824[8];
    u8 field_2b82c;
    u8 padding_2b82d[1];
    u16 field_2b82e;
    u16 field_2b830;
    u16 field_2b832;
    u16 field_2b834;
    u8 padding_2b836[8];
    u8 field_2b83e;
};
struct Data_func_ov019_02202038_arg0 {
    u8 padding_0[12100];
    u8 field_2f44;
    u8 padding_2f45[1103];
    u8 field_3394;
    u8 padding_3395[735];
    u8 field_3674;
    u8 padding_3675[367];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[1081];
    s16 field_406e;
    u8 padding_4070[20];
    u8 field_4084;
    u8 padding_4085[345];
    s16 field_41de;
    u8 padding_41e0[20];
    u8 field_41f4;
    u8 padding_41f5[345];
    s16 field_434e;
    u8 padding_4350[20];
    u8 field_4364;
    u8 padding_4365[367];
    u8 field_44d4;
    u8 padding_44d5[118677];
    u16 field_2146a;
    u8 padding_2146c[41668];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[120];
    s32 field_2b7e8;
    s32 field_2b7ec;
    u8 field_2b7f0;
    u8 field_2b7f1;
    u8 padding_2b7f2[14];
    s16 field_2b800;
    s16 field_2b802;
    s16 field_2b804;
    s16 field_2b806;
    u32 field_2b808;
    u8 padding_2b80c[34];
    u16 field_2b82e;
    u16 field_2b830;
    u16 field_2b832;
    u16 field_2b834;
    u8 padding_2b836[34];
    u32 field_2b858;
    u32 field_2b85c;
    u32 field_2b860;
};
struct Data_func_ov019_02202ad0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[12011];
    u8 field_2f44;
    u8 padding_2f45[4415];
    u8 field_4084;
    u8 padding_4085[367];
    u8 field_41f4;
    u8 padding_41f5[367];
    u8 field_4364;
    u8 padding_4365[367];
    u8 field_44d4;
};
struct Data_func_ov019_02202c3c_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177939];
    u32 field_2b76c;
    u8 padding_2b770[152];
    u32 field_2b808;
    u8 padding_2b80c[68];
    u32 field_2b850;
};
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021cad24;
s32 target_02031458(s32, s32, s32);
s32 target_02039dbc(void);
u32 target_0202d690(s32, s32, s32);
u32 target_021e389c(u32, u32, u32);
void target_02001c50(struct Data_func_02001c50_arg0 *, s32);
void target_02005b84(void *, s32);
void target_02005bb0(void *, s32);
void target_02005be0(struct Data_func_02005be0_arg0 *, s32);
void target_0200d49c(struct Data_func_0200d49c_arg0 *);
void target_0200ea20(struct Data_func_0200ea20_arg0 *, s32);
void target_0200ef44(struct Data_func_0200ef44_arg0 *, s16, s16);
void target_0208c368(u32 *, s8);
void target_021e31d0(struct Data_func_ov019_021e31d0_arg0 *, s32);
void target_021f7418(struct Data_func_ov019_021f7418_arg0 *);
void target_021f7470(struct Data_func_ov019_021f7470_arg0 *);
void target_021f750c(struct Data_func_ov019_021f750c_arg0 *);
void target_021f75ac(struct Data_func_ov019_021f75ac_arg0 *);
void target_021f76dc(struct Data_func_ov019_021f76dc_arg0 *);
void target_021fdb88(struct Data_func_ov019_021fdb88_arg0 *, s32);
void target_021fe0d0(struct Data_func_ov019_021fe0d0_arg0 *, s32);
void target_021feafc(struct Data_func_ov019_021feafc_arg0 *, s32);
void target_021ffe5c(struct Data_func_ov019_021ffe5c_arg0 *, s32);
void target_0220044c(struct Data_func_ov019_0220044c_arg0 *, s32);
void target_02200694(struct Data_func_ov019_02200694_arg0 *, s32);
void target_022008d0(struct Data_func_ov019_022008d0_arg0 *, s32);
void target_02201284(struct Data_func_ov019_02201284_arg0 *, s32);
void target_0220197c(struct Data_func_ov019_0220197c_arg0 *, s32);
void target_02201c10(struct Data_func_ov019_02201c10_arg0 *, s32);
void target_02201d1c(struct Data_func_ov019_02201d1c_arg0 *, s32);
void target_02202038(struct Data_func_ov019_02202038_arg0 *, s32);
void target_02202ad0(struct Data_func_ov019_02202ad0_arg0 *);
void target_02202c3c(struct Data_func_ov019_02202c3c_arg0 *, s32);


typedef struct { u32 first, second; } EditorPair;

void ov019_021ecc10_usa_editor_setup(struct Data_func_ov019_021ecc10_arg0 *arg0, struct Data_func_ov019_021ecc10_arg1 *arg1) {
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_14;
    u32 temp_r0_15;
    u32 temp_r0_16;
    u32 temp_r0_2;
    u32 temp_r0_4;
    u32 temp_r0_9;
    u8 *temp_r0_8;

    if (arg0->field_2b730 == 0x1D) {
        target_021e31d0((struct Data_func_ov019_021e31d0_arg0 *) arg0, 0);
    } else {
        *(EditorPair *)&arg1->field_5c = *(const EditorPair *)&target_020bfc00;
        *(EditorPair *)&arg1->field_b4 = *(const EditorPair *)&target_020bfc00;
        target_0200ea20((struct Data_func_0200ea20_arg0 *) arg1, 0);
        target_0200ef44((struct Data_func_0200ef44_arg0 *) arg1, 0, 0);
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x188) = 5;
    *(EditorPair *)&arg0->field_f3cc = *(const EditorPair *)&target_020bfc00;
    *(EditorPair *)&arg0->field_f844 = *(const EditorPair *)&target_020bfc00;
    *(EditorPair *)&arg0->field_11044 = *(const EditorPair *)&target_020bfc00;
    target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x1C80] + 0x10000), 0);
    target_02005be0((struct Data_func_02005be0_arg0 *) (&arg0->padding_0[0x9E0] + 0x2000), 0);
    target_0208c368((u32 *) (&arg0->padding_0[0x1E8] + 0x2800), 0x7F);
    temp_r0 = arg0->field_2b730;
    switch (temp_r0) {
case 0x3:


        if (target_02031458(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s32 *, 0x2B818)) != 1) {
            M2C_FIELD(arg0, s32 *, 0x2B734) = 4;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02200694((struct Data_func_ov019_02200694_arg0 *) arg0, 0);
            return;
        }
    case 0x4:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 5;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
        target_021f76dc((struct Data_func_ov019_021f76dc_arg0 *) arg0);
        return;
    case 0x5:


        temp_r0_2 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 4, 3), 0U, 1U);
        switch (temp_r0_2) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 6;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0xA;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021ffe5c((struct Data_func_ov019_021ffe5c_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x6:


        temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x2B810);
        switch (temp_r0_3) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 8;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_022008d0((struct Data_func_ov019_022008d0_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 7;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x7:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 9;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02201284((struct Data_func_ov019_02201284_arg0 *) arg0, 0);
        return;
    case 0x8:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0xC;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x9:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0xC;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0xA:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0xB;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_022008d0((struct Data_func_ov019_022008d0_arg0 *) arg0, 0);
        return;
    case 0xB:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0xC;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0xC:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 1;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021fdb88((struct Data_func_ov019_021fdb88_arg0 *) arg0, 0);
        return;
    case 0xE:


        temp_r0_4 = target_021e389c(target_0202d690((s32) (&arg0->padding_0[0x770] + 0x2B000 + (M2C_FIELD(arg0, s32 *, 0x2B7E8) * 8)), 0, 4), 0U, 6U);
        switch (temp_r0_4) {
        default:
            break;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0xF;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            break;
        case 2:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x10;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            break;
        case 3:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x12;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            break;
        case 4:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x17;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021ffe5c((struct Data_func_ov019_021ffe5c_arg0 *) arg0, 0);
            break;
        case 5:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x19;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            break;
        case 6:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1B;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021fe0d0((struct Data_func_ov019_021fe0d0_arg0 *) arg0, 0);
            break;
        }
        target_021f7470((struct Data_func_ov019_021f7470_arg0 *) arg0);
        return;
    case 0xF:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1C;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x11:
case 0x15:
case 0x16:
case 0x18:
case 0x1A:
case 0x1B:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1C;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x10:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x11;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_0220197c((struct Data_func_ov019_0220197c_arg0 *) arg0, 0);
        return;
    case 0x12:


        temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x2B810);
        switch (temp_r0_5) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x13;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            break;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x14;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            break;
        }
        target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
        return;
    case 0x13:
case 0x14:


        temp_r0_6 = M2C_FIELD(arg0, s32 *, 0x2B810);
        switch (temp_r0_6) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x15;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021ffe5c((struct Data_func_ov019_021ffe5c_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x16;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02201284((struct Data_func_ov019_02201284_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x17:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x18;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
        return;
    case 0x19:


        temp_r0_7 = M2C_FIELD(arg0, s32 *, 0x2B810);
        switch (temp_r0_7) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1A;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_0220044c((struct Data_func_ov019_0220044c_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1C;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x1C:


        temp_r0_8 = &arg0->padding_0[0x730];
        if (M2C_FIELD(arg0, u8 *, 0x2B7F0) != 0) {
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1D;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02202ad0((struct Data_func_ov019_02202ad0_arg0 *) arg0);
            target_02005bb0(&arg0->padding_0[0x1E8] + 0x2800, 0x10);
            return;
        }
        M2C_FIELD(arg0, s32 *, 0x2B734) = 1;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021fdb88((struct Data_func_ov019_021fdb88_arg0 *) arg0, 0);
        return;
    case 0x1D:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1E;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021fe0d0((struct Data_func_ov019_021fe0d0_arg0 *) arg0, 0);
        target_0200d49c((struct Data_func_0200d49c_arg0 *) (&arg0->padding_0[0xB4] + 0xF000));
        target_0200d49c((struct Data_func_0200d49c_arg0 *) (&arg0->padding_0[0x344] + 0xEC00));
        target_0200d49c((struct Data_func_0200d49c_arg0 *) (&arg0->padding_0[0x1D4] + 0xEC00));
        target_021f7418((struct Data_func_ov019_021f7418_arg0 *) arg0);
        if (target_02039dbc() == 0) {
            return;
        }
        target_02005b84(&arg0->padding_0[0x1E8] + 0x2800, 0x16D);
        return;
    case 0x1E:


        temp_r0_9 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 0, 4), 0U, 7U);
        switch (temp_r0_9) {
        default:
            break;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x1F;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021fe0d0((struct Data_func_ov019_021fe0d0_arg0 *) arg0, 0);
            break;
        case 2:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x38;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            break;
        case 3:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
            break;
        case 4:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x39;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            break;
        case 5:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3C;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021fe0d0((struct Data_func_ov019_021fe0d0_arg0 *) arg0, 0);
            break;
        case 6:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3E;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021fe0d0((struct Data_func_ov019_021fe0d0_arg0 *) arg0, 0);
            break;
        }
        target_021f750c((struct Data_func_ov019_021f750c_arg0 *) arg0);
        return;
    case 0x1F:


        temp_r0_10 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 4, 4), 0U, 5U);
        switch (temp_r0_10) {
        default:
            break;
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x20;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            break;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
            break;
        case 2:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x29;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            break;
        case 3:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x30;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021ffe5c((struct Data_func_ov019_021ffe5c_arg0 *) arg0, 0);
            break;
        case 4:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x31;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021fe0d0((struct Data_func_ov019_021fe0d0_arg0 *) arg0, 0);
            break;
        case 5:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x35;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021ffe5c((struct Data_func_ov019_021ffe5c_arg0 *) arg0, 0);
            break;
        }
        target_021f75ac((struct Data_func_ov019_021f75ac_arg0 *) arg0);
        return;
    case 0x20:


        temp_r0_11 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 8, 2), 0U, 1U);
        switch (temp_r0_11) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x25;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x21;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x21:


        temp_r0_12 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 0xA, 2), 0U, 1U);
        switch (temp_r0_12) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x22;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_022008d0((struct Data_func_ov019_022008d0_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x23;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021ffe5c((struct Data_func_ov019_021ffe5c_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x22:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x25;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
        return;
    case 0x23:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x24;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_022008d0((struct Data_func_ov019_022008d0_arg0 *) arg0, 0);
        return;
    case 0x24:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x25;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
        return;
    case 0x25:


        temp_r0_13 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 0x24, 2), 0U, 2U);
        switch (temp_r0_13) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x27;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02201c10((struct Data_func_ov019_02201c10_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x28;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02201d1c((struct Data_func_ov019_02201d1c_arg0 *) arg0, 0);
            return;
        case 2:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x26;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_022008d0((struct Data_func_ov019_022008d0_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x26:
case 0x27:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x28;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02201d1c((struct Data_func_ov019_02201d1c_arg0 *) arg0, 0);
        return;
    case 0x28:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x29:


        temp_r0_14 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 8, 4), 0U, 1U);
        switch (temp_r0_14) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x2A;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x2E;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021ffe5c((struct Data_func_ov019_021ffe5c_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x2A:


        temp_r0_15 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 0xC, 3), 0U, 1U);
        switch (temp_r0_15) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x2C;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_022008d0((struct Data_func_ov019_022008d0_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x2B;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x2B:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x2D;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02201284((struct Data_func_ov019_02201284_arg0 *) arg0, 0);
        return;
    case 0x2C:
case 0x2D:
case 0x2F:
case 0x30:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x2E:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x2F;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_022008d0((struct Data_func_ov019_022008d0_arg0 *) arg0, 0);
        return;
    case 0x31:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x32;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
        return;
    case 0x32:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x33;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02201284((struct Data_func_ov019_02201284_arg0 *) arg0, 0);
        return;
    case 0x33:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x34;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02201d1c((struct Data_func_ov019_02201d1c_arg0 *) arg0, 0);
        return;
    case 0x34:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x35:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x36;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_022008d0((struct Data_func_ov019_022008d0_arg0 *) arg0, 0);
        return;
    case 0x36:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x37;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02201d1c((struct Data_func_ov019_02201d1c_arg0 *) arg0, 0);
        return;
    case 0x37:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x38:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x39:


        temp_r0_16 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 4, 8), 0U, 1U);
        switch (temp_r0_16) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3A;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_0220044c((struct Data_func_ov019_0220044c_arg0 *) arg0, 0);
            return;
        case 1:
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
            return;
        }
        break;
    case 0x3A:


        if (target_02031458(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s32 *, 0x2B818)) != 1) {
            M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3B;
            target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
            target_02200694((struct Data_func_ov019_02200694_arg0 *) arg0, 0);
            return;
        }
    case 0x3B:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x3C:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3D;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021fe0d0((struct Data_func_ov019_021fe0d0_arg0 *) arg0, 0);
        return;
    case 0x3D:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x3E:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x3F;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x3F:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 1;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021fdb88((struct Data_func_ov019_021fdb88_arg0 *) arg0, 0);
        return;
    case 0x42:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x43;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_021feafc((struct Data_func_ov019_021feafc_arg0 *) arg0, 0);
        return;
    case 0x43:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x44;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202038((struct Data_func_ov019_02202038_arg0 *) arg0, 0);
        return;
    case 0x44:


        M2C_FIELD(arg0, s32 *, 0x2B734) = 0x40;
        target_02001c50((struct Data_func_02001c50_arg0 *) (&arg0->padding_0[0x730] + 0x2B000), 0);
        target_02202c3c((struct Data_func_ov019_02202c3c_arg0 *) arg0, 0);
        return;
        return;
    }
}
