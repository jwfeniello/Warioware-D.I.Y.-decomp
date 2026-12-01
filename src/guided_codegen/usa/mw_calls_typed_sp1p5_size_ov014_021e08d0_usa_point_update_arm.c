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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e277c;
extern M2C_UNK target_021e2c00;
extern M2C_UNK target_021e2c98;
extern M2C_UNK target_021e395c;
extern M2C_UNK target_021e3968;
extern M2C_UNK target_021e3974;
extern M2C_UNK target_021e3980;
extern M2C_UNK target_021e39a8;
extern M2C_UNK target_021e39b4;
extern M2C_UNK target_021e39c0;
extern M2C_UNK target_021e39cc;
extern s32 target_01ff82f0();
extern s32 target_01ff8364();
extern s32 target_01ff8540();
extern s32 target_0200136c();
extern s32 target_0200274c();
extern s32 target_02003b50();
extern s32 target_02003e9c();
extern s32 target_02005ba4();
extern s32 target_02005f30();
extern s32 target_02005f8c();
extern s32 target_0200604c();
extern s32 target_02007f08();
extern s32 target_020085c0();
extern s32 target_020088e0();
extern s32 target_02008d08();
extern s32 target_02008dec();
extern s32 target_02008e20();
extern s32 target_02009380();
extern s32 target_02009b20();
extern s32 target_02009b8c();
extern s32 target_0200aa2c();
extern s32 target_0200aff0();
extern s32 target_0200b288();
extern s32 target_0200b360();
extern s32 target_0200c2e0();
extern s32 target_0200c390();
extern s32 target_0200c3cc();
extern s32 target_0200e360();
extern s32 target_0200ea20();
extern s32 target_0200ee2c();
extern s32 target_0200ee5c();
extern s32 target_0200ef78();
extern s32 target_0200f144();
extern s32 target_0200f274();
extern s32 target_0200f3b4();
extern s32 target_02010eb0();
extern s32 target_020114b0();
extern s32 target_020118bc();
extern s32 target_02011960();
extern s32 target_02011cc8();
extern s32 target_02011dbc();
extern s32 target_02011ddc();
extern s32 target_02012198();
extern s32 target_020176c4();
extern s32 target_0202da58();
extern s32 target_02035678();
extern s32 target_02035ad4();
extern s32 target_02037bd4();
extern s32 target_02038290();
extern s32 target_020388fc();
extern s32 target_02038ca0();
extern s32 target_02038cf0();
extern s32 target_02038d04();
extern s32 target_02038d8c();
extern s32 target_02038dd0();
extern s32 target_02038de4();
extern s32 target_02039d4c();
extern s32 target_02039d9c();
extern s32 target_02039dbc();
extern s32 target_0203ac8c();
extern s32 target_0203b2e8();
extern s32 target_02045e50();
extern s32 target_02046ca8();
extern s32 target_02046d6c();
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2c10;
extern s32 target_021a2c18;
extern s32 target_021a2c24;
extern s32 target_021a2c28;
extern s32 target_021a5d24;
extern s32 target_021b5d24;
extern s32 target_021defd8();
extern s32 target_021dfc24();
extern s32 target_021e0ae8();
extern s32 target_021e180c();
extern s32 target_021e18a8();
extern s32 target_021e1c78();
extern s32 target_021e1dd8();
extern s32 target_021e1f4c();
extern s32 target_021e2330();
extern s32 target_021e23e4();
extern s32 target_021e25fc();
extern s32 target_021e2648();
extern s32 target_021e273c;
extern s32 target_021e27bc;
extern s32 target_021e283c;
extern s32 target_021e2e9c;
extern s32 target_021e2f1c;
extern s32 target_021e2f9c;
extern s32 target_021e30a4;
extern s32 target_021e335c;
extern s32 target_021e345c;
extern s32 target_021e369c;
extern s32 target_021e398c;
extern s32 target_021e3998;
extern s32 target_021e39e0;
extern s32 target_021e39f4;
extern s32 target_021e3a08;
extern u8 target_021a2b6e;

void ov014_021e08d0_usa_point_update(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    outgoing_0 = 0;
    target_02037bd4((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    target_0200f274(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e2c00, s32 *, 0x100);
        point.y = VOL_FIELD(&target_021e2c00, s32 *, 0x104) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    VOL_FIELD(arg0, u8 *, 0xCB0) = (u8) (VOL_FIELD(arg0, u8 *, 0xCB0) & ~1);
}
