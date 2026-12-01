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
struct Data_func_02011960_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[358];
    s16 field_16e;
};
struct Data_func_ov027_021dfb58_arg0 {
    u8 padding_0[53636];
    u32 field_d184;
    u8 padding_d188[4];
    u32 field_d18c;
    u8 padding_d190[48];
    u32 field_d1c0;
};
struct Data_func_ov027_021dfb58_arg1 {
    u8 padding_0[20];
    u16 field_14;
};
struct Data_func_ov027_021dffec_arg0 {
    u8 padding_0[53640];
    u32 field_d188;
    u8 padding_d18c[8];
    u32 field_d194;
    u8 padding_d198[44];
    u32 field_d1c4;
};
struct Data_func_ov027_021dffec_arg1 {
    u8 padding_0[22];
    u16 field_16;
};
struct Data_func_ov027_021e0c74_arg0 {
    u8 padding_0[53696];
    u32 field_d1c0;
};
struct Data_func_ov027_021e0e3c_arg0 {
    u8 padding_0[53696];
    u32 field_d1c0;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021e1454;
extern M2C_UNK target_021e145c;
extern struct Data_func_020059b4_arg0 target_020c97d8;
extern void *target_021cb850;
s32 target_020346b8(s32, s32);
s32 target_0208e9f8(s32, s32, s32, s32, s32, s32);
s32 target_020b3f68(s32, s32);
u16 * target_020059b4(struct Data_func_020059b4_arg0 *);
u16 target_02034698(s32, s32);
void target_02005ba4(void *, s32);
void target_02011960(struct Data_func_02011960_arg0 *, s32, s32);
void target_0208c368(u32 *, s8);
void target_0208c3b0(u32 *, s32, s32);
void target_0208c3d0(u32 *, s32, s8);
void target_0208c3f0(u32 *, u16);

void ov027_021dffec_usa_variable_lifetimes(struct Data_func_ov027_021dffec_arg0 *arg0, struct Data_func_ov027_021dffec_arg1 *arg1) {
    s32 var_r4;
    s32 var_r1;
    s32 temp_r2;
    u32 temp_r3;
    u32 temp_r5;

    var_r4 = arg0->field_d194 + (M2C_FIELD(target_020059b4(&target_020c97d8), u16 *, 2) - arg0->field_d188);
    if (var_r4 > 0xB2) {
        var_r4 = 0xB2;
    }
    if (var_r4 < 0x8E) {
        var_r4 = 0x8E;
    }
    arg1->field_16 = (u16) var_r4;
    temp_r5 = arg0->field_d1c4;
    arg0->field_d1c4 = (u32) target_020b3f68((0xB2 - var_r4) << 0xC, 0x24);
    if (var_r4 <= 0x8E) {
        arg0->field_d1c4 = 0x1000;
    }
    if (var_r4 >= 0xB2) {
        arg0->field_d1c4 = 0;
    }
    M2C_FIELD(&target_0219f010, s8 *, 0xEC) = (s8) ((s32) (arg0->field_d1c4 * 0x7F) >> 0xC);
    temp_r3 = arg0->field_d1c4;
    if (temp_r5 == temp_r3) {
        return;
    }
    var_r1 = 0;
    while (var_r1 < 0x18) {
        temp_r2 = var_r1 * 0xAA;
        if ((((s32) temp_r5 < temp_r2) && ((s32) temp_r3 >= temp_r2)) || (((s32) temp_r5 >= temp_r2) && ((s32) temp_r3 < temp_r2))) {
            target_02005ba4(&arg0->padding_0[0x154] + 0xD000, 0x3A);
            return;
        }
        var_r1 += 1;
    }
    return;
}
