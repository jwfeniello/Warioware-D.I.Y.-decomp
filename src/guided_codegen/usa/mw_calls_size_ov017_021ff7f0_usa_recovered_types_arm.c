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


 target_0200136c();
 target_02008e20();
 target_02009380();
 target_0200aa2c();
 target_0200e360();
 target_0200ea20();
 target_0200ee5c();
 target_0200ef44();
 target_0200ef78();
 target_0200f084();
 target_02011960();
 target_02038c68();
 target_021f6b84();
 target_021f6fd0();
 target_021f7424();
 target_021f74ac();
 target_021f75ac();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02202600;
extern M2C_UNK target_0220328c;
extern M2C_UNK target_02203544;
extern M2C_UNK target_02203704;
extern M2C_UNK target_02203944;
extern M2C_UNK target_02203d04;
extern M2C_UNK target_02204184;
extern M2C_UNK target_02204984;
extern M2C_UNK target_02205524;
extern M2C_UNK target_02205874;
extern M2C_UNK target_02205be4;
extern M2C_UNK target_02205da4;
extern M2C_UNK target_02206024;
extern M2C_UNK target_02206424;
extern s32 target_02030964();
extern s32 target_020b3f68();
extern s32 target_021a2ba4;
extern s32 target_021a2c24;
extern s32 target_021a2c64;
extern s32 target_02206ca4;

s32 ov017_021ff7f0_usa_recovered_types(s32 arg0, s32 arg1, s32 arg2) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD((M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + arg1), u8 *, 0xB8FC) != 0) {
        return 1;
    }
    if (M2C_FIELD(((u8 *)(M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + (arg1 * 4)) + arg2), u8 *, 0xB90B) != 0) {
        return 1;
    }
    return 0;
}
