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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_0220a244;
extern M2C_UNK target_0220ad1c;
extern M2C_UNK target_0220ae9e;
extern M2C_UNK target_0220aea0;
extern M2C_UNK target_0220b09e;
extern M2C_UNK target_0220b0a0;
extern M2C_UNK target_0220b5dc;
extern M2C_UNK target_0220b5de;
extern s32 target_02005ba4();
extern s32 target_02005bb0();
extern s32 target_0200aa2c();
extern s32 target_0200aa6c();
extern s32 target_0200c3cc();
extern s32 target_0200d78c();
extern s32 target_0200d814();
extern s32 target_0200e47c();
extern s32 target_0200ea20();
extern s32 target_0200ee2c();
extern s32 target_0200eed4();
extern s32 target_0200eeec();
extern s32 target_0200ef44();
extern s32 target_0200f084();
extern s32 target_0200f274();
extern s32 target_0200f67c();
extern s32 target_02011960();
extern s32 target_02012198();
extern s32 target_02031e70();
extern s32 target_02031ebc();
extern s32 target_020346e8();
extern s32 target_02037bd4();
extern s32 target_02037cf8();
extern s32 target_0203822c();
extern s32 target_02038290();
extern s32 target_02038880();
extern s32 target_020388fc();
extern s32 target_02039324();
extern s32 target_0203956c();
extern s32 target_02039814();
extern s32 target_02039834();
extern s32 target_0203984c();
extern s32 target_02039864();
extern s32 target_0204f2b4();
extern s32 target_02088374();
extern s32 target_020956d8();
extern s32 target_020b6384();
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2be4;
extern s32 target_021a2bf4;
extern s32 target_021a2c08;
extern s32 target_021a2c1c;
extern s32 target_021a2c20;
extern s32 target_021a2c24;
extern s32 target_021a2c9c;
extern s32 target_021deb10();
extern s32 target_021def24();
extern s32 target_021f3460();
extern s32 target_021f3560();
extern s32 target_021f374c();
extern s32 target_021f38f0();
extern s32 target_021f4430();
extern s32 target_021f4464();
extern s32 target_021f44b0();
extern s32 target_021f4510();
extern s32 target_021f4584();
extern s32 target_021f46b4();
extern s32 target_021f4ca0();
extern s32 target_021f4ce0();
extern s32 target_021f4d20();
extern s32 target_021f5ba0();
extern s32 target_021f6550();
extern s32 target_021f66a4();
extern s32 target_021f6df4();
extern s32 target_021f6f18();
extern s32 target_021f719c();
extern s32 target_021f7238();
extern s32 target_021f7928();
extern s32 target_021f7958();
extern s32 target_021f7a8c();
extern s8 target_021a2b6b;
extern u32 target_021a2bfc;
extern u8 target_021a2b75;
extern void *target_021a2bf8;

void ov018_021efa54_usa_point_update(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r2;

    outgoing_0 = 0;
    target_02037bd4((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    target_0200f274(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_0220a244, s32 *, 0x210);
        point.y = M2C_FIELD(&target_0220a244, s32 *, 0x214) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    VOL_FIELD(arg0, u8 *, 0xCB0) = (u8) (VOL_FIELD(arg0, u8 *, 0xCB0) & ~1);
    target_021f4510(arg0);
}
