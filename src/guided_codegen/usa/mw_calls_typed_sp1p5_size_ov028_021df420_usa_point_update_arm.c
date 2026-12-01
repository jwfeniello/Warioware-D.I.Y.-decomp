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
extern M2C_UNK target_01ffe200;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021df94c;
extern M2C_UNK target_021df95c;
extern M2C_UNK target_021dfa68;
extern M2C_UNK target_021dfae0;
extern M2C_UNK target_021dfea0;
extern M2C_UNK target_021dfea8;
extern M2C_UNK target_021dfebc;
extern M2C_UNK target_021dfed0;
extern M2C_UNK target_021dfedc;
extern M2C_UNK target_021dfee8;
extern M2C_UNK target_021dfef4;
extern M2C_UNK target_021dff08;
extern M2C_UNK target_021dff18;
extern M2C_UNK target_021dff60;
extern M2C_UNK target_021dff6c;
extern s32 target_01ff8024();
extern s32 target_01ff82f0();
extern s32 target_01ff8364();
extern s32 target_01ff8398();
extern s32 target_01ff8f88();
extern s32 target_02001304();
extern s32 target_0200136c();
extern s32 target_0200274c();
extern s32 target_02003b50();
extern s32 target_02003e9c();
extern s32 target_02005b84();
extern s32 target_0200604c();
extern s32 target_020079c0();
extern s32 target_02007a08();
extern s32 target_02007a58();
extern s32 target_02007eb0();
extern s32 target_02007f08();
extern s32 target_020085c0();
extern s32 target_020088e0();
extern s32 target_02008c18();
extern s32 target_02008c44();
extern s32 target_02008d08();
extern s32 target_02008dec();
extern s32 target_02008e20();
extern s32 target_02008fac();
extern s32 target_0200910c();
extern s32 target_02009380();
extern s32 target_020095d4();
extern s32 target_02009b20();
extern s32 target_02009b8c();
extern s32 target_0200aa2c();
extern s32 target_0200aff0();
extern s32 target_0200b288();
extern s32 target_0200b360();
extern s32 target_0200d75c();
extern s32 target_0200d78c();
extern s32 target_0200d814();
extern s32 target_0200e360();
extern s32 target_0200ea20();
extern s32 target_0200ee2c();
extern s32 target_0200f828();
extern s32 target_0200f888();
extern s32 target_02010eb0();
extern s32 target_020114b0();
extern s32 target_020118bc();
extern s32 target_02011960();
extern s32 target_02012198();
extern s32 target_020123a0();
extern s32 target_02016854();
extern s32 target_020168f8();
extern s32 target_020169b0();
extern s32 target_02032274();
extern s32 target_02035678();
extern s32 target_02035ad4();
extern s32 target_02039dbc();
extern s32 target_02089fc4();
extern s32 target_021a0ad0;
extern s32 target_021df180();
extern s32 target_021df540();
extern s32 target_021df664();
extern s32 target_021df840();
extern s32 target_021df880();
extern s32 target_021df99c;
extern s32 target_021dfb20;
extern s32 target_021dff2c;
extern s32 target_021dff3c;
extern s32 target_021dff4c;

void ov028_021df420_usa_point_update(void *arg0) {
    s8 outgoing_0;

    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x3158), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021dfa68, s32 *, 0x20);
        point.y = VOL_FIELD(&target_021dfa68, s32 *, 0x24) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x320C)) = point;
    }
}
