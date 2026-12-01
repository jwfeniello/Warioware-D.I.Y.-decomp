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
M2C_UNK target_01ff82f0();
M2C_UNK target_01ff8398();
M2C_UNK target_01ff8540();
M2C_UNK target_01ff87cc();
M2C_UNK target_0200136c();
M2C_UNK target_020060ec();
M2C_UNK target_02008ec0();
M2C_UNK target_02009420();
extern M2C_UNK target_020cad10;
extern M2C_UNK target_021a185c;
extern M2C_UNK target_021edc6c;
extern M2C_UNK target_021edc98;
extern M2C_UNK target_021ee044;
extern M2C_UNK target_021ee4d8;
extern M2C_UNK target_0221ccbc;
extern M2C_UNK target_0221d150;
extern M2C_UNK target_0221d3ec;
extern M2C_UNK target_0221d690;
s32 target_0200b394();
s32 target_0200b46c();

void ov028_021e9308_eur_m2c_tables_sweep_sp2p4_array7_s(void *arg0) {
    s32 var_r9;
    s32 var_r9_2;
    s32 var_r9_3;

    target_0200136c(&target_021ee4d8);
    var_r9 = 0;
    do {
        target_01ff8540((var_r9 * 0x28) + (arg0 + 0x4230C), *(u32 *)((u8 *)&target_021edc98 + ((var_r9 * 4))), 0, 0);
        var_r9 += 1;
    } while (var_r9 < 0xB);
    target_01ff82f0(arg0 + 0x424C4, 1, 1);
    target_01ff8398(arg0 + 0x424C4, 0);
    var_r9_2 = 0;
    do {
        target_02009420((var_r9_2 * 0x14) + (arg0 + 0x424EC), *(u32 *)((u8 *)&target_021edc6c + ((var_r9_2 * 4))), 0, 0);
        var_r9_2 += 1;
    } while (var_r9_2 < 0xB);
    var_r9_3 = 0;
    do {
        target_02009420((var_r9_3 * 0x14) + (arg0 + 0x425C8), *(u32 *)((u8 *)&target_021ee044 + ((var_r9_3 * 4))), 0, 0);
        var_r9_3 += 1;
    } while (var_r9_3 < 0x5F);
    target_01ff87cc(arg0 + 0x424C4, 0x27, 0);
    target_02008ec0(&target_021a185c, 0);
    M2C_FIELD(arg0, s32 *, 0x422EC) = target_0200b394(arg0 + 0x422F4, &target_0221ccbc, 0);
    M2C_FIELD(arg0, s32 *, 0x422F0) = target_0200b46c(arg0 + 0x422F8, &target_0221d150, 0);
    M2C_FIELD(arg0, s32 *, 0x422FC) = target_0200b394(arg0 + 0x42304, &target_0221d3ec, 0);
    M2C_FIELD(arg0, s32 *, 0x42300) = target_0200b46c(arg0 + 0x42308, &target_0221d690, 0);
    target_020060ec(&target_020cad10, 0x34);
}

