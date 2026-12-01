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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK target_0200136c();
M2C_UNK target_02007af8();
M2C_UNK target_02009420();
extern M2C_UNK target_021ec460;
extern M2C_UNK target_021ec518;
extern M2C_UNK target_021ec538;
extern M2C_UNK target_021ec698;
extern M2C_UNK target_021ec6a8;
extern M2C_UNK target_021ec6b8;
extern M2C_UNK target_021ec6c8;
extern M2C_UNK target_021ec6d8;
extern M2C_UNK target_021ec6ec;
extern M2C_UNK target_021ec720;
extern M2C_UNK target_021ec74c;
extern M2C_UNK target_021f1ab8;
extern M2C_UNK target_021f1d30;
extern M2C_UNK target_021f1d3c;
extern M2C_UNK target_021f1d50;
extern M2C_UNK target_021f1d64;
extern M2C_UNK target_021f1d7c;

void ov004_021e3dc0_eur_m2c_tables_sweep_sp2p4_array23_s(void *arg0) {
    s32 var_r9;
    s32 var_r9_10;
    s32 var_r9_11;
    s32 var_r9_2;
    s32 var_r9_3;
    s32 var_r9_4;
    s32 var_r9_5;
    s32 var_r9_6;
    s32 var_r9_7;
    s32 var_r9_8;
    s32 var_r9_9;

    target_0200136c(&target_021f1d30);
    target_02009420(arg0 + 0x30C4, &target_021f1d3c, 0, 0);
    target_02009420(arg0 + 0x30D8, &target_021f1d50, 0, 0);
    target_0200136c(&target_021f1ab8);
    var_r9 = 0;
    do {
        target_02009420((var_r9 * 0x14) + (arg0 + 0x2C50), *(u32 *)((u8 *)&target_021ec6ec + ((var_r9 * 4))), 0, 0);
        var_r9 += 1;
    } while (var_r9 < 5);
    var_r9_2 = 0;
    do {
        target_02009420((var_r9_2 * 0x14) + (arg0 + 0x2CB4), *(u32 *)((u8 *)&target_021ec6c8 + ((var_r9_2 * 4))), 0, 0);
        var_r9_2 += 1;
    } while (var_r9_2 < 4);
    var_r9_3 = 0;
    do {
        target_02009420((var_r9_3 * 0x14) + (arg0 + 0x2D04), *(u32 *)((u8 *)&target_021ec518 + ((var_r9_3 * 4))), 0, 0);
        var_r9_3 += 1;
    } while (var_r9_3 < 2);
    var_r9_4 = 0;
    do {
        target_02009420((var_r9_4 * 0x14) + (arg0 + 0x2D2C), *(u32 *)((u8 *)&target_021ec6d8 + ((var_r9_4 * 4))), 0, 0);
        var_r9_4 += 1;
    } while (var_r9_4 < 5);
    var_r9_5 = 0;
    do {
        target_02009420((var_r9_5 * 0x14) + (arg0 + 0x2D90), *(u32 *)((u8 *)&target_021ec6b8 + ((var_r9_5 * 4))), 0, 0);
        var_r9_5 += 1;
    } while (var_r9_5 < 4);
    var_r9_6 = 0;
    do {
        target_02009420((var_r9_6 * 0x14) + (arg0 + 0x2DE0), *(u32 *)((u8 *)&target_021ec538 + ((var_r9_6 * 4))), 0, 0);
        var_r9_6 += 1;
    } while (var_r9_6 < 2);
    var_r9_7 = 0;
    do {
        target_02009420((var_r9_7 * 0x14) + (arg0 + 0x2E08), *(u32 *)((u8 *)&target_021ec698 + ((var_r9_7 * 4))), 0, 0);
        var_r9_7 += 1;
    } while (var_r9_7 < 4);
    var_r9_8 = 0;
    do {
        target_02009420((var_r9_8 * 0x14) + (arg0 + 0x2E58), *(u32 *)((u8 *)&target_021ec720 + ((var_r9_8 * 4))), 0, 0);
        var_r9_8 += 1;
    } while (var_r9_8 < 0xB);
    var_r9_9 = 0;
    do {
        target_02009420((var_r9_9 * 0x14) + (arg0 + 0x2F34), *(u32 *)((u8 *)&target_021ec460 + ((var_r9_9 * 4))), 0, 0);
        var_r9_9 += 1;
    } while (var_r9_9 < 2);
    var_r9_10 = 0;
    do {
        target_02009420((var_r9_10 * 0x14) + (arg0 + 0x2F5C), *(u32 *)((u8 *)&target_021ec74c + ((var_r9_10 * 4))), 0, 0);
        var_r9_10 += 1;
    } while (var_r9_10 < 0xE);
    var_r9_11 = 0;
    do {
        target_02009420((var_r9_11 * 0x14) + (arg0 + 0x3074), *(u32 *)((u8 *)&target_021ec6a8 + ((var_r9_11 * 4))), 0, 0);
        var_r9_11 += 1;
    } while (var_r9_11 < 4);
    target_02007af8(arg0 + 0x313C, &target_021f1d64, 0);
    target_02007af8(arg0 + 0x3148, &target_021f1d7c, 0);
}

