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

struct Data_func_0200a90c_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u32 field_10;
    u16 field_14;
};
struct Data_func_0200aa2c_arg0 {
    u8 padding_0[120];
    s16 field_78;
};
struct Data_func_0200ac00_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[88];
    u16 field_78;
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
struct Data_func_0200ee2c_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_func_02011960_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_0201dc78_arg0 {
    u8 padding_0[9164];
    u32 field_23cc;
};
struct Data_func_0201dd94_arg0 {
    u8 padding_0[9157];
    u8 field_23c5;
    u8 padding_23c6[6];
    u32 field_23cc;
};
struct Data_func_0201de60_arg0 {
    u8 padding_0[6753];
    u8 field_1a61;
    u8 field_1a62;
};
struct Data_func_0201def8_arg0 {
    u8 padding_0[9164];
    u32 field_23cc;
};
struct Data_func_0202878c_arg1 {
    u8 padding_0[165];
    u8 field_a5;
};
struct Data_func_0203a2dc_arg0 {
    u8 padding_0[368];
    u32 field_170;
    u8 padding_174[4];
    u32 field_178;
    u8 padding_17c[12];
    u8 field_188;
};
struct Data_func_02042694_arg0 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_02042c20_arg0 {
    u8 padding_0[684];
    u32 field_2ac;
};
struct Data_func_02043ae4_arg0 {
    u8 padding_0[80];
    u32 field_50;
    u8 padding_54[100];
    u32 field_b8;
    u8 padding_bc[4];
    u32 field_c0;
    u8 field_c4;
    u8 padding_c5[1];
    u8 field_c6;
    u8 padding_c7[1];
    u16 field_c8;
    u16 field_ca;
    u8 field_cc;
};
struct Data_func_ov005_021ea9f4_arg0 {
    u8 padding_0[9717];
    u8 field_25f5;
};
struct Data_func_ov005_021fa288_arg0 {
    u8 padding_0[9716];
    u8 field_25f4;
};
struct Data_func_ov005_021fc26c_arg0 {
    u8 padding_0[9524];
    u32 field_2534;
    u8 padding_2538[80];
    u32 field_2588;
    u32 field_258c;
};
struct Data_func_ov005_021fc584_arg0 {
    u8 padding_0[9688];
    u32 field_25d8;
};
struct Data_func_ov005_021fd1e0_arg0 {
    u8 padding_0[9676];
    u32 field_25cc;
    u8 padding_25d0[39];
    u8 field_25f7;
};
struct Data_func_ov005_021fd248_arg0 {
    u8 padding_0[9719];
    u8 field_25f7;
};
struct Data_func_ov005_021fd478_arg0 {
    u8 padding_0[9633];
    u8 field_25a1;
};
struct Data_func_ov005_021fdb5c_arg0 {
    u8 padding_0[9633];
    u8 field_25a1;
};
struct Data_func_ov005_021fdc7c_arg0 {
    u8 padding_0[2868];
    u8 field_b34;
};
struct Data_func_ov005_02201b00_arg0 {
    u8 padding_0[9564];
    u32 field_255c;
};
struct Data_func_ov005_02201bec_arg0 {
    u8 padding_0[9718];
    u8 field_25f6;
    u8 padding_25f7[529];
    u8 field_2808;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_022038e0;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205588;
extern M2C_UNK target_022055f8;
extern s32 target_021a2760;
extern s8 target_022084dc;
extern struct Data_func_0201dc78_arg0 *target_021a2b34;
extern struct Data_func_0202878c_arg1 target_021a5d24;
s32 target_0202878c(void *, struct Data_func_0202878c_arg1 *, s32);
s32 target_0202da58(void *);
s32 target_020400d8(s32, s32);
s32 target_021ea9f4(struct Data_func_ov005_021ea9f4_arg0 *);
s32 target_021fa288(struct Data_func_ov005_021fa288_arg0 *);
s32 target_021fe940(void *, s32, s32, s32);
s32 target_021ff5a0(void *);
s32 target_0220137c(void *);
s32 target_0220247c(s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
void target_02005bb0(void *, s32);
void target_0200a90c(struct Data_func_0200a90c_arg0 *);
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_0200ac00(struct Data_func_0200ac00_arg0 *);
void target_0200e47c(struct Data_func_0200e47c_arg0 *);
void target_0200ea20(struct Data_func_0200ea20_arg0 *, s32);
void target_0200ee2c(struct Data_func_0200ee2c_arg0 *, s32);
void target_02011960(struct Data_func_02011960_arg0 *, s32, s32);
void target_0201dd94(struct Data_func_0201dd94_arg0 *);
void target_0201de60(struct Data_func_0201de60_arg0 *);
void target_0201def8(struct Data_func_0201def8_arg0 *);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_0203a2dc(struct Data_func_0203a2dc_arg0 *, u32);
void target_02041490(void *, M2C_UNK *, M2C_UNK *, s32);
void target_02041bbc(void *, u32);
void target_02042694(struct Data_func_02042694_arg0 *);
void target_02042c20(struct Data_func_02042c20_arg0 *, void *);
void target_02043ae4(struct Data_func_02043ae4_arg0 *, s32);
void target_021fc26c(struct Data_func_ov005_021fc26c_arg0 *, s32, s32);
void target_021fc71c(void *, s8 *, s32);
void target_021fd248(struct Data_func_ov005_021fd248_arg0 *);
void target_021fd478(struct Data_func_ov005_021fd478_arg0 *);
void target_021ff8f0(void *);
void target_021ff934(void *);
void target_021fff00(void *);
void target_0220185c(void *, s32, s32, s32);
void target_02201a5c(void *, void *, s32, s32);
void target_02201b00(struct Data_func_ov005_02201b00_arg0 *, void *, s32, s32);
void target_02201bec(struct Data_func_ov005_02201bec_arg0 *, s32, s8);
void target_02201d50(void *, s32, s32, s8);
void target_02201e48(void *, s32, s32, u32);

void ov005_021fd248_usa_point_update(struct Data_func_ov005_021fd248_arg0 *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;
    u8 *var_r1;

    if (arg0->field_25f7 != 0) {
        if (arg0->padding_0[0x25AB] != 0) {
            var_r1 = &arg0->padding_0[0xE8] + 0x26000;
        } else {
            var_r1 = NULL;
        }
        target_02042c20((struct Data_func_02042c20_arg0 *) (&arg0->padding_0[0x3DC] + 0x22800), var_r1);
        target_02041490(&arg0->padding_0[0x3DC] + 0x22800, (s32 *) &target_021a5d24, VOL_FIELD(arg0, s32 **, 0x22BD4), VOL_FIELD(arg0, s32 *, 0x22B84));
        target_02041bbc(&arg0->padding_0[0x3DC] + 0x22800, (u32) arg0->field_25f7);
        target_02042694((struct Data_func_02042694_arg0 *) (&arg0->padding_0[0x3DC] + 0x22800));
        {
            struct Point { s32 x, y; } point;
            point.x = VOL_FIELD(&target_02204fa0, s32 *, 0x5E0);
            point.y = VOL_FIELD(&target_02204fa0, s32 *, 0x5E4) - 0x70;
            *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22E90)) = point;
        }
        return;
    }
    target_02201e48(arg0, 1, 0, 0U);
}
