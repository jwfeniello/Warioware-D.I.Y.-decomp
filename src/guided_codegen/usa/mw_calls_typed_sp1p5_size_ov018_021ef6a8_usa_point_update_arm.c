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
extern M2C_UNK *target_021a2c08;
extern M2C_UNK *target_021a2c20;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_0220a244;
extern M2C_UNK target_0220b5de;
extern s32 target_01ff8364();
extern s32 target_0200274c();
extern s32 target_02005ba4();
extern s32 target_02008dec();
extern s32 target_0200aa2c();
extern s32 target_0200c390();
extern s32 target_0200c3cc();
extern s32 target_0200d3d8();
extern s32 target_0200ea20();
extern s32 target_0200f274();
extern s32 target_02011960();
extern s32 target_02012198();
extern s32 target_020346e8();
extern s32 target_02035ad4();
extern s32 target_02037bd4();
extern s32 target_02037cf8();
extern s32 target_02038290();
extern s32 target_020388fc();
extern s32 target_02038a28();
extern s32 target_02038ca0();
extern s32 target_02039814();
extern s32 target_02039864();
extern s32 target_021a2760;
extern s32 target_021a2bf4;
extern s32 target_021a2bfc;
extern s32 target_021a2c0c;
extern s32 target_021a2c24;
extern s32 target_021a2c48;
extern s32 target_021ed3c8();
extern s32 target_021ed9a0();
extern s32 target_021f33b0();
extern s32 target_021f3698();
extern s32 target_021f38f0();
extern s32 target_021f43fc();
extern s32 target_021f4430();
extern s32 target_021f44b0();
extern s32 target_021f5fec();
extern s32 target_021f6550();
extern s32 target_021f66a4();
extern s32 target_021f6df4();
extern s32 target_021f7a8c();
extern u8 *target_021a2bf8;
extern u8 *target_021a2c1c;
extern u8 target_021a2b60;
extern u8 target_021a2b6a;
extern u8 target_021a2b6b;
extern u8 target_021a2b75;
extern u8 target_021a5e24;

void ov018_021ef6a8_usa_point_update(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;
    s32 var_r3;

    if (target_021f7a8c((s32) arg0, target_021a2bfc) != 0) {
        var_r3 = 1;
    } else {
        var_r3 = 3;
    }
    outgoing_0 = 0;
    target_02037bd4((s32) arg0, arg1, 0U, var_r3, outgoing_0);
    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x1BC84), 2, 0x10, 8, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_0220a244, s32 *, 0x1F8);
        point.y = VOL_FIELD(&target_0220a244, s32 *, 0x1FC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1BD38)) = point;
    }
}
