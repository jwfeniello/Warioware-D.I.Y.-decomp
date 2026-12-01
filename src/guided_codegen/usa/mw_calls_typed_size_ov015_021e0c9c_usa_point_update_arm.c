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
};
struct Data_func_02002298_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u8 padding_74[45];
    u8 field_a1;
    u8 padding_a2[3];
    u8 field_a5;
};
struct Data_func_02008dec_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02008fac_arg2 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_func_0200aa2c_arg0 {
    u8 padding_0[120];
    s16 field_78;
};
struct Data_func_0200e47c_arg0 {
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
struct Data_func_02017330_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[16];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u8 padding_3c[12];
    u32 field_48;
    u8 padding_4c[5];
    u8 field_51;
};
struct Data_func_02038d04_arg0 {
    u32 field_0;
    u8 padding_4[8988];
    u32 field_2320;
};
struct Data_Class_CKeyboard {
    u32 field_0;
    u8 padding_4[212];
    u32 field_d8;
};
struct Data_Class_CGTBeit {
    u32 field_0;
    u8 padding_4[12];
    u32 field_10;
    u8 padding_14[36];
    u32 field_38;
    u8 padding_3c[90128];
    u32 field_1604c;
    u8 padding_16050[47696];
    u32 field_21aa0;
    u32 field_21aa4;
    u32 field_21aa8;
};
struct Data_func_ov015_021dfed8_arg0 {
    u8 padding_0[90400];
    u32 field_16120;
    u32 field_16124;
};
struct Data_func_ov015_021e0024_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov015_021e0330_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_func_ov015_021e0a70_arg0 {
    u8 padding_0[90400];
    u32 field_16120;
    u32 field_16124;
};
struct Data_func_ov015_021e0c9c_arg0 {
    u8 padding_0[90400];
    u32 field_16120;
    u32 field_16124;
};
struct Data_func_ov015_021e0e1c_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e3040;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 *target_021cb850;
extern s32 target_020c0b68;
extern s32 target_020c0b6c;
extern s32 target_020c0b70;
extern s32 target_020c0b74;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2b8c;
extern s32 target_021a2bb4;
extern s32 target_021a2bbc;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c30;
extern s32 target_021a2c38;
extern s32 target_021a2c44;
extern s32 target_021a2c54;
extern s32 target_021a2c6c;
extern s32 target_021a2c70;
extern s32 target_021a2c78;
extern s32 target_021a2c80;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
extern s32 target_021a2cac;
extern s32 target_021a2d24;
extern s32 target_021b5d24;
extern s32 target_021cb86c;
extern s8 target_021a2b63;
extern u8 *target_021c5d24;
s32 target_0202d284(s32, s32);
s32 target_0202da58(void *);
s32 target_0202ed64(M2C_UNK *, s32);
s32 target_020308d8(u8 *, u8 *);
s32 target_02030b08(void *, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
u32 target_021e19c0(void *, s32);
u8 target_0202a4d8(M2C_UNK *, s32, s32);
void * target_021e1a48(void *);
void target_01ff8364(struct Data_func_01ff8364_arg0 *);
void target_02002298(struct Data_func_02002298_arg0 *, s32);
void target_0200274c(void);
void target_02005ba4(void *, s32);
void target_02005f8c(void *, s32);
void target_02008dec(struct Data_func_02008dec_arg0 *);
void target_02008fac(void *, s32, struct Data_func_02008fac_arg2 *);
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_0200c390(M2C_UNK *, s32);
void target_0200e47c(struct Data_func_0200e47c_arg0 *);
void target_0200ea20(struct Data_func_0200ea20_arg0 *, s32);
void target_0200ee5c(struct Data_func_0200ee5c_arg0 *, s32, s32, s32);
void target_0200f084(struct Data_func_0200f084_arg0 *, s16, s32, u16, u8);
void target_02012198(struct Data_func_02012198_arg0 *, s32, s32, s32, u8);
void target_02017330(struct Data_func_02017330_arg0 *);
void target_0202a4c8(M2C_UNK *, s32, s32, s8);
void target_0202b26c(void *, void *, s32);
void target_0202b2c0(void *);
void target_0202be60(M2C_UNK *, s32 *, s32, u32, s32);
void target_0202c25c(M2C_UNK *);
void target_0202cfec(M2C_UNK *, s32, s32, s32, s32, s32, s32, s32);
void target_0203566c(void);
void target_02035ad4(void);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_02038290(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void target_020388fc(void *, void *, s32, s32, u8, s16, s16, s32);
void target_02038cf0(void);
void target_02038d04(struct Data_func_02038d04_arg0 *);
void target_02039d4c(void *, s32);
void target_0203b2e8(struct Data_Class_CKeyboard *);
void target_021dee74(struct Data_Class_CGTBeit *);
void target_021dfb9c(struct Data_Class_CGTBeit *);
void target_021e0a70(struct Data_func_ov015_021e0a70_arg0 *);
void target_021e1088(void *);
void target_021e1954(void *);

void ov015_021e0c9c_usa_point_update(struct Data_func_ov015_021e0c9c_arg0 *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    u32 temp_r1;

    VOL_FIELD(VOL_FIELD(&target_021cad24, void **, 0xB2C), s8 *, 0xA5) = 2;
    target_02005f8c(&target_020ca010, 0x10);
    outgoing_0 = 1;
    target_02012198((struct Data_func_02012198_arg0 *) (&arg0->padding_0[0x6C] + 0x16000), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e3040, u32 *, 0x98);
        point.y = VOL_FIELD(&target_021e3040, s32 *, 0x9C) - 0x70;
        *(struct Point *)&(arg0->field_16120) = point;
    }
}
