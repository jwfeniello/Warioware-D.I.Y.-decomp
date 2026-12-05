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

struct Data_func_02007b0c_arg1 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_02007b0c_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_02008ddc_arg0 {
    u8 padding_0[14];
    u16 field_e;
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
struct Data_func_0200ea20_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_02010eb0_arg0 {
    u8 padding_0[204];
    u32 field_cc;
    u32 field_d0;
};
struct Data_func_020118bc_arg0 {
    u8 padding_0[224];
    u32 field_e0;
    u32 field_e4;
};
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b70;
extern s32 target_021f0810;
extern s32 target_021f096c;
extern s32 target_021f097c;
extern struct Data_func_02007b0c_arg1 target_021f0a4c;
extern struct Data_func_02008ddc_arg0 target_021a0ae4;
extern struct Data_func_02008ddc_arg0 target_021a0b34;
extern u16 *target_021a2c6c;
extern u32 target_021f0e10;
extern u32 target_021f1858;
extern u32 target_021f3310;
extern u64 target_020b3f68_pair();
s32 target_02007eb0(s32);
s32 target_020b3f68(s32, s32);
u32 target_02007b0c(struct Data_func_02007b0c_arg0 *, struct Data_func_02007b0c_arg1 *, s32);
void target_0200136c(M2C_UNK *);
void target_02005b84(void *, s32);
void target_02007a58(s32, M2C_UNK *, s32);
void target_020088e0(s32, M2C_UNK *, s32, s32);
void target_02008a28(s32, u32 *, s32, s32);
void target_02008ddc(struct Data_func_02008ddc_arg0 *, s16, s32);
void target_02008fac(void *, s32, struct Data_func_02008fac_arg2 *);
void target_0200aa2c(struct Data_func_0200aa2c_arg0 *, s16);
void target_0200b1c0(void *, s32, u32 *, s32, u8);
void target_0200ea20(struct Data_func_0200ea20_arg0 *, s32);
void target_02010eb0(struct Data_func_02010eb0_arg0 *, void *);
void target_020118bc(struct Data_func_020118bc_arg0 *, s32, s32, s32);

void ov025_021e91e4_usa_boundedarrays_v0(void *arg0) {
    struct ObjectArray_arg0_43e9c_170_3 { u8 before[278172]; u8 items[3][368]; };
    u8 outgoing_0;
    s32 temp_r9;
    s32 var_r7;
    s32 var_r8;
    u16 temp_r7;
    u16 var_r0;
    void *temp_r1;
    void *temp_r6;

    target_0200136c(&target_021f0810);
    M2C_FIELD(&target_020c94f4, s32 *, 0x30) = 7;
    M2C_FIELD(&target_020c94f4, s32 *, 0x158) = 7;
    M2C_FIELD(&target_020c94f4, s32 *, 0x48) = 6;
    M2C_FIELD(&target_020c94f4, s32 *, 0x170) = 6;
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x15;
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = 0x15;
    M2C_FIELD(&target_020c94f4, s32 *, 0xBC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x18C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x190) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x194) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x24) = 1;
    target_02008ddc(&target_021a0ae4, 3, 0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x14C) = 1;
    target_02008ddc(&target_021a0b34, 3, 0);
    target_02007a58((0xC * target_02007eb0(0x14)) + (s32) &target_021a0a6c, &target_021f096c, 0);
    target_02007a58((0xC * target_02007eb0(0x24)) + (s32) &target_021a0a6c, &target_021f096c, 0);
    target_02008a28(0x35, &target_021f0e10, 0, 1);
    target_020088e0(0x16, &target_021f097c, 0, 0);
    target_020088e0(0x26, &target_021f097c, 0, 0);
    target_02008fac(&target_021a0af8, 0, arg0 + 0x42344);
    target_02008fac(&target_021a0b48, 0, arg0 + 0x423A8);
    M2C_FIELD(&target_021a0ad0, s8 *, 0x38) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x88) = 1;
    M2C_FIELD(arg0, s32 *, 0x44FE4) = 0;
    M2C_FIELD(arg0, s32 *, 0x44FDC) = 0;
    M2C_FIELD(arg0, s8 *, 0x44FE1) = 1;
    outgoing_0 = 1;
    target_0200b1c0(&target_021a0b70, 0x10, &target_021f1858, 0, outgoing_0);
    outgoing_0 = 1;
    target_0200b1c0(&target_021a0b70, 0x20, &target_021f3310, 0, outgoing_0);
    target_02007b0c((struct Data_func_02007b0c_arg0 *) ((0xC * target_02007eb0(0x18)) + (s32) &target_021a0a6c), &target_021f0a4c, 0);
    target_02007b0c((struct Data_func_02007b0c_arg0 *) ((0xC * target_02007eb0(0x28)) + (s32) &target_021a0a6c), &target_021f0a4c, 0);
    target_020118bc(arg0 + 0x42ECC, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x43038) = 0x18;
    target_0200aa2c(arg0 + 0x42F94, 4);
    M2C_FIELD(arg0, s16 *, 0x42EE0) = 0;
    M2C_FIELD(arg0, s16 *, 0x42EE2) = 0;
    target_0200ea20(arg0 + 0x42ECC, 0);
    target_020118bc(arg0 + 0x4348C, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x435F8) = 0x18;
    target_0200ea20(arg0 + 0x4348C, 0);
    target_020118bc(arg0 + 0x438DC, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x43A48) = 0x18;
    target_0200ea20(arg0 + 0x438DC, 0);
    var_r8 = 0;
    if (target_021a2c6c != NULL) {
        var_r0 = *target_021a2c6c;
    } else {
        var_r0 = 0;
    }
    temp_r7 = var_r0;
    temp_r6 = arg0 + 0x43E9C;
    do {
        temp_r9 = var_r8 * 0x170;
        target_020118bc(temp_r6 + temp_r9, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
        temp_r1 = arg0 + temp_r9;
        M2C_FIELD(temp_r1, s16 *, 0x44008) = 0x18;
        M2C_FIELD(temp_r1, s16 *, 0x43EB0) = (s16) ((var_r8 * 8) + 0x8E);
        M2C_FIELD(temp_r1, s16 *, 0x43EB2) = 0x5C;
        target_0200ea20(temp_r6 + temp_r9, 0);
        var_r8 += 1;
    } while (var_r8 < 3);
    target_0200aa2c(arg0 + 0x43F64, (s16) (SECOND_REG(target_020b3f68_pair(target_020b3f68((s32) temp_r7, 0x64), 0xA)) + 0x16));
    target_0200aa2c(arg0 + 0x440D4, (s16) (SECOND_REG(target_020b3f68_pair(target_020b3f68((s32) temp_r7, 0xA), 0xA)) + 0x16));
    target_0200aa2c(arg0 + 0x44244, (s16) (SECOND_REG(target_020b3f68_pair((s32) temp_r7, 0xA)) + 0x16));
    target_020118bc(arg0 + 0x43D2C, M2C_FIELD(arg0, s32 *, 0x42304), M2C_FIELD(arg0, s32 *, 0x42308), 0);
    M2C_FIELD(arg0, s16 *, 0x43E98) = 0x28;
    target_0200ea20(arg0 + 0x43D2C, 0);
    target_020118bc(arg0 + 0x42D5C, M2C_FIELD(arg0, s32 *, 0x42304), M2C_FIELD(arg0, s32 *, 0x42308), 0);
    M2C_FIELD(arg0, s16 *, 0x42EC8) = 0x28;
    target_0200aa2c(arg0 + 0x42E24, 0x1C);
    M2C_FIELD(arg0, s16 *, 0x42D70) = 0x78;
    M2C_FIELD(arg0, s16 *, 0x42D72) = 0x14;
    target_0200ea20(arg0 + 0x42D5C, 0);
    target_020118bc(arg0 + 0x43A4C, M2C_FIELD(arg0, s32 *, 0x42304), M2C_FIELD(arg0, s32 *, 0x42308), 0);
    M2C_FIELD(arg0, s16 *, 0x43BB8) = 0x28;
    target_0200aa2c(arg0 + 0x43B14, 0x16);
    M2C_FIELD(arg0, s16 *, 0x43A60) = 0x30;
    M2C_FIELD(arg0, s16 *, 0x43A62) = 0x14;
    target_0200ea20(arg0 + 0x43A4C, 0);
    target_020118bc(arg0 + 0x43BBC, M2C_FIELD(arg0, s32 *, 0x42304), M2C_FIELD(arg0, s32 *, 0x42308), 0);
    M2C_FIELD(arg0, s16 *, 0x43D28) = 0x28;
    target_0200aa2c(arg0 + 0x43C84, 0x17);
    M2C_FIELD(arg0, s16 *, 0x43BD0) = 0x60;
    M2C_FIELD(arg0, s16 *, 0x43BD2) = 0x15;
    target_0200ea20(arg0 + 0x43BBC, 0);
    target_02010eb0(arg0 + 0x2704, arg0 + 0x438DC);
    target_02010eb0(arg0 + 0x2704, arg0 + 0x42ECC);
    target_02010eb0(arg0 + 0x2704, arg0 + 0x4348C);
    target_02010eb0(arg0 + 0x2704, arg0 + 0x43D2C);
    var_r7 = 0;
    do {
        target_02010eb0(arg0 + 0x2704, (void *) ((s32)(((struct ObjectArray_arg0_43e9c_170_3 *)arg0)->items[var_r7])));
        var_r7 += 1;
    } while (var_r7 < 3);
    target_02010eb0(arg0 + 0x2704, arg0 + 0x42D5C);
    target_02010eb0(arg0 + 0x2704, arg0 + 0x43A4C);
    target_02010eb0(arg0 + 0x2704, arg0 + 0x43BBC);
    target_02005b84(arg0 + 0x411C8, 0x1ED);
}

