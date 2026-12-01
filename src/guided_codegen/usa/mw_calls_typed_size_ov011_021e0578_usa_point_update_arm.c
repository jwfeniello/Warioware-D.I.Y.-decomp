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

struct Data_func_0200138c_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 field_c;
    u8 padding_d[3];
    u32 field_10;
    u8 field_14;
    u8 field_15;
    u8 padding_16[2];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
};
struct Data_func_02001c34_arg0 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
};
struct Data_func_02005b54_arg0 {
    u8 padding_0[4];
    u8 field_4;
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
struct Data_Class_CScr {
    u32 field_0;
    u32 field_4;
};
struct Data_func_0200aa2c_arg0 {
    u8 padding_0[120];
    s16 field_78;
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
struct Data_func_02011758_arg0 {
    u32 field_0;
    u8 padding_4[184];
    u8 field_bc;
    u8 padding_bd[175];
    u16 field_16c;
    u16 field_16e;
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
struct Data_func_02035084_arg1 {
    u32 field_0;
    u8 padding_4[16];
    u32 field_14;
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
struct Data_func_ov011_021de4e0_arg0 {
    u32 field_0;
    u8 padding_4[212];
    u32 field_d8;
};
struct Data_func_ov011_021de508_arg0 {
    u32 field_0;
    u8 padding_4[52];
    u32 field_38;
    u8 padding_3c[9356];
    u32 field_24c8;
    u32 field_24cc;
    u32 field_24d0;
    u32 field_24d4;
    u32 field_24d8;
    u8 padding_24dc[74888];
    u32 field_14964;
    u32 field_14968;
    u8 padding_1496c[504];
    u32 field_14b64;
    u8 padding_14b68[28];
    u32 field_14b84;
    u32 field_14b88;
    u8 field_14b8c;
    u8 padding_14b8d[3];
    u32 field_14b90;
    u8 padding_14b94[96];
    u32 field_14bf4;
    u32 field_14bf8;
    u32 field_14bfc;
    u8 padding_14c00[1232];
    u32 field_150d0;
};
struct Data_func_ov011_021e0318_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_func_ov011_021e0464_arg0 {
    u8 padding_0[86204];
    u8 field_150bc;
};
struct Data_func_ov011_021e04c0_arg0 {
    u8 padding_0[86204];
    u8 field_150bc;
};
struct Data_func_ov011_021e0538_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[84207];
    u8 field_14948;
    u8 padding_14949[1907];
    u8 field_150bc;
};
struct Data_func_ov011_021e0578_arg0 {
    u8 padding_0[86204];
    u8 field_150bc;
};
struct Data_func_ov011_021e05f8_arg0 {
    u8 padding_0[83816];
    u32 field_14768;
    u32 field_1476c;
};
struct Data_func_ov011_021e17ac_arg0 {
    u8 padding_0[84880];
    u32 field_14b90;
    u8 padding_14b94[1321];
    u8 field_150bd;
};
struct Data_func_ov011_021e19d8_arg0 {
    u8 padding_0[84980];
    u32 field_14bf4;
};
struct Data_func_ov011_021e1a54_arg0 {
    u8 padding_0[84324];
    u32 field_14964;
    u8 padding_14968[512];
    u32 field_14b68;
};
struct Data_func_ov011_021e1c88_arg0 {
    u8 padding_0[84840];
    u32 field_14b68;
};
struct Data_func_ov011_021e1f7c_arg0 {
    u8 padding_0[84852];
    u32 field_14b74;
    u32 field_14b78;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ba9c0;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021e34e0;
extern M2C_UNK target_021e34fc;
extern M2C_UNK target_021e5b20;
extern M2C_UNK target_021e5e98;
extern M2C_UNK target_021e5ef8;
extern M2C_UNK target_021e5f68;
extern s32 target_01ffe200;
extern struct Data_func_02035084_arg1 target_021e5bd4;
extern u64 target_020b3f68_pair();
s32 target_01ff80b4(M2C_UNK *, s32, s32);
s32 target_02012898(void *);
s32 target_020b3f68(s32, s32);
void * target_02005b54(struct Data_func_02005b54_arg0 *);
void * target_02008c44(struct Data_Class_CScr *);
void * target_0200feb4(struct Data_func_0200feb4_arg0 *);
void * target_02011758(struct Data_func_02011758_arg0 *);
void * target_02011f90(struct Data_func_02011f90_arg0 *);
void * target_02035084(struct Data_func_02035084_arg0 *, struct Data_func_02035084_arg1 *);
void * target_021de4e0(struct Data_func_ov011_021de4e0_arg0 *);
void target_0200138c(struct Data_func_0200138c_arg0 *);
void target_02001c34(struct Data_func_02001c34_arg0 *);
void target_02005ba4(void *, s32);
void target_02005f8c(void *, s32);
void target_02008c18(struct Data_func_02008c18_arg0 *);
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_0200d814(struct Data_func_0200d814_arg0 *);
void target_0200ea20(struct Data_func_0200ea20_arg0 *, s32);
void target_0200f274(void *, u16);
void target_02012198(struct Data_func_02012198_arg0 *, s32, s32, s32, u8);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_0208c3d0(u32 *, s32, s8);
void target_020b5f70(void *, s32, s32, void *, void *);
void target_021e0318(struct Data_func_ov011_021e0318_arg0 *, s16, s16);
void target_021e17ac(struct Data_func_ov011_021e17ac_arg0 *, s16, s16, s32);
void target_021e3190(void *, u8);

void ov011_021e0578_usa_point_update(struct Data_func_ov011_021e0578_arg0 *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    if (arg0->field_150bc == 0) {
        arg0->field_150bc = 1;
        outgoing_0 = 0;
        target_02037bd4(arg0, arg1, 0U, 1, outgoing_0);
        VOL_FIELD(arg1, s32 *, 0xC) = 0;
        arg0->padding_0[0x58] |= 0x80;
        target_0200f274(arg1, 8U);
        {
            struct Point { s32 x, y; } point;
            point.x = VOL_FIELD(&target_021e5b20, s32 *, 0x30);
            point.y = VOL_FIELD(&target_021e5b20, s32 *, 0x34) - 0x70;
            *(struct Point *)&(VOL_FIELD(arg1, s32 *, 0xB4)) = point;
        }
    }
}
