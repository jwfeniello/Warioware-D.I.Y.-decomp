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

struct Data_func_01ffdcbc_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[60];
    u8 field_44;
    u8 field_45;
};
struct Data_func_02001c50_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
};
struct Data_func_02005bbc_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_func_02005be0_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_func_0200906c_arg0 {
    u8 padding_0[10];
    u16 field_a;
    u16 field_c;
};
struct Data_func_0200aa2c_arg0 {
    u8 padding_0[120];
    s16 field_78;
};
struct Data_func_0200d49c_arg0 {
    u8 padding_0[8];
    u8 field_8;
};
struct Data_func_0200e360_arg0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_0200e460_arg0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_func_0200e4a4_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
};
struct Data_func_0200e560_arg0 {
    u8 padding_0[56];
    u16 field_38;
    u16 field_3a;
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
struct Data_func_0200eeec_arg0 {
    u8 padding_0[22];
    s16 field_16;
    u8 padding_18[34];
    s16 field_3a;
};
struct Data_func_0200ef44_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_func_02011960_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_02011994_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_02016854_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_func_02032fd8_arg0 {
    u8 padding_0[200];
    u32 field_c8;
    u8 padding_cc[20];
    u32 field_e0;
    u8 padding_e4[4];
    u32 field_e8;
    u8 padding_ec[12];
    u32 field_f8;
};
struct Data_func_02038ca0_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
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
};
struct Data_func_ov019_021e9d6c_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[32];
    s16 field_38;
    s16 field_3a;
};
struct Data_func_ov019_021ea030_arg0 {
    u8 padding_0[62332];
    u32 field_f37c;
    u8 padding_f380[816];
    u32 field_f6b0;
};
struct Data_func_ov019_021ea0a4_arg0 {
    u8 padding_0[62332];
    u32 field_f37c;
    u8 padding_f380[816];
    u32 field_f6b0;
};
struct Data_func_ov019_021ea530_arg0 {
    u8 padding_0[62332];
    u32 field_f37c;
};
struct Data_func_ov019_021ea67c_arg0 {
    u8 padding_0[62332];
    u32 field_f37c;
};
struct Data_func_ov019_021ea7a4_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021ea85c_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021ea970_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021ea9f0_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021eaa8c_arg0 {
    u8 padding_0[63476];
    u32 field_f7f4;
};
struct Data_func_ov019_021eac24_arg1 {
    u8 padding_0[32];
    u8 field_20;
};
struct Data_func_ov019_021eae04_arg0 {
    u8 padding_0[69620];
    u32 field_10ff4;
};
struct Data_func_ov019_021eae04_arg1 {
    u8 padding_0[12];
    u32 field_c;
};
struct Data_func_ov019_021eb30c_arg0 {
    u8 padding_0[72864];
    u8 field_11ca0;
};
struct Data_func_ov019_021eb874_arg1 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov019_021efb48_arg0 {
    u8 padding_0[88];
    u8 field_58;
};
struct Data_func_ov019_021efb48_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_021f17e0_arg2 {
    u8 padding_0[364];
    s16 field_16c;
};
struct Data_func_ov019_021f697c_arg0 {
    u8 padding_0[9636];
    u32 field_25a4;
    u32 field_25a8;
};
struct Data_func_ov019_021f69e8_arg0 {
    u8 padding_0[9676];
    u32 field_25cc;
    u32 field_25d0;
};
struct Data_func_ov019_021f73c0_arg0 {
    u8 padding_0[61628];
    u8 field_f0bc;
};
struct Data_func_ov019_021f7418_arg0 {
    u8 padding_0[61628];
    u8 field_f0bc;
};
struct Data_func_ov019_021f7470_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
};
struct Data_func_ov019_021f750c_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
};
struct Data_func_ov019_021f7684_arg0 {
    u8 padding_0[61628];
    u8 field_f0bc;
};
struct Data_func_ov019_021f76dc_arg0 {
    u8 padding_0[61260];
    u8 field_ef4c;
};
struct Data_func_ov019_021f9654_arg0 {
    u8 padding_0[69568];
    u32 field_10fc0;
    u32 field_10fc4;
};
struct Data_func_ov019_021fc8a0_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov019_021fd5b0_arg0 {
    u8 padding_0[88];
    u8 field_58;
};
struct Data_func_ov019_021fdb88_arg0 {
    u8 padding_0[88];
    u8 field_58;
};
struct Data_func_ov019_021fde10_arg0 {
    u8 padding_0[88];
    u8 field_58;
};
struct Data_func_ov019_022011e0_arg0 {
    u8 padding_0[12100];
    u8 field_2f44;
    u8 padding_2f45[2207];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[367];
    u8 field_3da4;
    u8 padding_3da5[367];
    u8 field_3f14;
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
};
struct Data_func_ov019_022041c0_arg0 {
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
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ba9c0;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_022089dc;
extern M2C_UNK target_0220b5e0;
extern s32 target_01ffe200;
extern s32 target_021a2760;
extern s32 target_021cb850;
extern struct Data_func_0200906c_arg0 target_021a0b20;
extern struct Data_func_0200906c_arg0 target_021a0b5c;
extern u64 target_020b4174_pair();
s16 target_0200eeec(struct Data_func_0200eeec_arg0 *);
s32 target_01ff80b4(M2C_UNK *, s32, s32);
s32 target_0200604c(void *, s32);
s32 target_0202dde8(s32);
s32 target_0202de40(s32);
s32 target_0202de9c(s32);
s32 target_02030a34(void *, s32, s32);
s32 target_02030ad8(s32, s32);
s32 target_02030f94(s32, s32);
s32 target_020313b4(s32);
s32 target_02031458(s32, s32, s32);
s32 target_02039dbc(void);
s32 target_020b3f68(s32, s32);
s32 target_020b4174(s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
u32 target_0200e360(struct Data_func_0200e360_arg0 *);
u32 target_0202d690(s32, s32, s32);
u32 target_021e389c(u32, u32, u32);
void target_01ffc2e4(u8 *, s32);
void target_01ffd0e0(u8 *, s32);
void target_01ffd8f4(void **, s32, s32, s32);
void target_01ffdcbc(struct Data_func_01ffdcbc_arg0 *, s32, s32, s32);
void target_02001c50(struct Data_func_02001c50_arg0 *, s32);
void target_02005b84(void *, s32);
void target_02005ba4(void *, s32);
void target_02005bb0(void *, s32);
void target_02005bbc(struct Data_func_02005bbc_arg0 *, s32);
void target_02005be0(struct Data_func_02005be0_arg0 *, s32);
void target_02008ec0(void *, s32, s32, u32, u32, s32);
void target_0200906c(struct Data_func_0200906c_arg0 *, s32, s32, u32, u32, void *, s32, s32);
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_0200d49c(struct Data_func_0200d49c_arg0 *);
void target_0200e460(struct Data_func_0200e460_arg0 *);
void target_0200e4a4(struct Data_func_0200e4a4_arg0 *);
void target_0200e560(struct Data_func_0200e560_arg0 *, s16, s16);
void target_0200ea20(struct Data_func_0200ea20_arg0 *, s32);
void target_0200ee2c(struct Data_func_0200ee2c_arg0 *, s32);
void target_0200ef44(struct Data_func_0200ef44_arg0 *, s16, s16);
void target_02011910(void *);
void target_02011960(struct Data_func_02011960_arg0 *, s32, s32);
void target_02011994(struct Data_func_02011994_arg0 *, s32, s32);
void target_02016854(struct Data_func_02016854_arg0 *, void *, s32, s16);
void target_02032fd8(struct Data_func_02032fd8_arg0 *, s32, s32);
void target_02038ca0(struct Data_func_02038ca0_arg0 *, void *, s32);
void target_02039864(struct Data_func_02039864_arg0 *);
void target_0208c368(u32 *, s8);
void target_021e31d0(struct Data_func_ov019_021e31d0_arg0 *, s32);
void target_021e8274(void *, void *);
void target_021e93b8(u32 *, s32, s32);
void target_021ea514(u32 *, s32, s32);
void target_021eb858(s16 *, s32, s16);
void target_021f17e0(void *, s8, struct Data_func_ov019_021f17e0_arg2 *, M2C_UNK *, s32);
void target_021f697c(struct Data_func_ov019_021f697c_arg0 *, s32, s32, s32, s32);
void target_021f69e8(struct Data_func_ov019_021f69e8_arg0 *, s32, s32, s32, s32);
void target_021f73c0(struct Data_func_ov019_021f73c0_arg0 *);
void target_021f7418(struct Data_func_ov019_021f7418_arg0 *);
void target_021f7470(struct Data_func_ov019_021f7470_arg0 *);
void target_021f750c(struct Data_func_ov019_021f750c_arg0 *);
void target_021f75ac(void *);
void target_021f7684(struct Data_func_ov019_021f7684_arg0 *);
void target_021f76dc(struct Data_func_ov019_021f76dc_arg0 *);
void target_021f7b18(void *, s32);
void target_021f908c(void *);
void target_021f9654(struct Data_func_ov019_021f9654_arg0 *);
void target_021f9724(void *);
void target_021fb9cc(void *, s16, s16, s32);
void target_021fc800(void *);
void target_021fc8a0(struct Data_func_ov019_021fc8a0_arg0 *);
void target_021fd3ac(void *);
void target_021fd5b0(struct Data_func_ov019_021fd5b0_arg0 *, s32, s32, s32);
void target_021fdb88(struct Data_func_ov019_021fdb88_arg0 *, s32);
void target_021fde10(struct Data_func_ov019_021fde10_arg0 *, s32);
void target_021fe0d0(void *, s32);
void target_021feafc(void *, s32);
void target_021ffe5c(void *, s32);
void target_0220044c(void *, s32);
void target_02200694(void *, s32);
void target_022008d0(void *, s32);
void target_022011e0(struct Data_func_ov019_022011e0_arg0 *, s32);
void target_02201284(void *, s32);
void target_022018bc(void *);
void target_0220197c(void *, s32);
void target_02201c10(void *, s32);
void target_02201d1c(void *, s32);
void target_02202038(void *, s32);
void target_02202ad0(struct Data_func_ov019_02202ad0_arg0 *);
void target_02202c3c(struct Data_func_ov019_02202c3c_arg0 *, s32);
void target_02203818(void *);
void target_02203fc4(void *);
void target_022041c0(struct Data_func_ov019_022041c0_arg0 *);
void target_02204278(struct Data_func_ov019_02204278_arg0 *, s32, s32);

void ov019_021ea9f0_usa_point_update(struct Data_func_ov019_021ea9f0_arg0 *arg0) {
    M2C_UNK outgoing_14;
    M2C_UNK outgoing_10;
    s32 outgoing_c;
    s32 outgoing_8;
    void *outgoing_4;
    u32 outgoing_0;
    s32 temp_r1;

    if ((s32) arg0->field_f7f4 >= 0x78000) {
        outgoing_0 = 0x10;
        outgoing_4 = &arg0->padding_0[0x124] + 0x2800;
        outgoing_8 = 0;
        outgoing_c = 0;
        target_0200906c(&target_021a0b20, 4, 7, 0x18U, outgoing_0, outgoing_4, outgoing_8, outgoing_c);
        target_0200ea20((struct Data_func_0200ea20_arg0 *) (&arg0->padding_0[0x3E8] + 0xF400), 0);
        arg0->field_f7f4 = 0;
        {
            struct Point { s32 x, y; } point;
            point.x = VOL_FIELD(&target_0220b5e0, s32 *, 0x118);
            point.y = VOL_FIELD(&target_0220b5e0, s32 *, 0x11C) - 0x70;
            *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xF844)) = point;
        }
    }
}
