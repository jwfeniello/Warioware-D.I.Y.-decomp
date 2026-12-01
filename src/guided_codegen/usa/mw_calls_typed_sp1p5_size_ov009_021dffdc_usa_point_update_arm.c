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
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a5855;
extern M2C_UNK target_021a58d5;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e0f60;
extern M2C_UNK target_021e0f7c;
extern M2C_UNK target_021e1b80;
extern M2C_UNK target_021e3c6c;
extern M2C_UNK target_021e3c7c;
extern M2C_UNK target_021e3c8c;
extern M2C_UNK target_021e3c9c;
extern M2C_UNK target_021e3cb0;
extern M2C_UNK target_021e3d4c;
extern M2C_UNK target_021e3d5c;
extern M2C_UNK target_021e3d6c;
extern M2C_UNK target_021e3d7c;
extern s32 target_0200136c();
extern s32 target_02001c50();
extern s32 target_0200274c();
extern s32 target_02003b50();
extern s32 target_02003e9c();
extern s32 target_020059b4();
extern s32 target_02005ba4();
extern s32 target_02005bb0();
extern s32 target_02005bbc();
extern s32 target_02007a58();
extern s32 target_02007eb0();
extern s32 target_020085c0();
extern s32 target_020088e0();
extern s32 target_02008ddc();
extern s32 target_02008e20();
extern s32 target_02008ec0();
extern s32 target_0200906c();
extern s32 target_02009380();
extern s32 target_0200962c();
extern s32 target_02009b20();
extern s32 target_0200a90c();
extern s32 target_0200aff0();
extern s32 target_0200b288();
extern s32 target_0200b360();
extern s32 target_0200c2e0();
extern s32 target_0200c390();
extern s32 target_0200c4e8();
extern s32 target_0200c558();
extern s32 target_0200ea20();
extern s32 target_0200f084();
extern s32 target_02010eb0();
extern s32 target_020114b0();
extern s32 target_02012198();
extern s32 target_02035678();
extern s32 target_02035ad4();
extern s32 target_02037bd4();
extern s32 target_020b3f68();
extern s32 target_021a2760;
extern s32 target_021df5ac();
extern s32 target_021e0098();
extern s32 target_021e01c4();
extern s32 target_021e02ec();
extern s32 target_021e06fc();
extern s32 target_021e0bc0();
extern s32 target_021e0dcc();
extern s32 target_021e0f98;
extern s32 target_021e1018;
extern s32 target_021e10d8;
extern s32 target_021e1d2c;
extern s32 target_021e206c;
extern s32 target_021e236c;
extern s32 target_021e3cc4;
extern s32 target_021e3cd8;
extern s32 target_021e3cec;
extern s32 target_021e3cfc;
extern s32 target_021e3d10;
extern s32 target_021e3d28;
extern s32 target_021e3d3c;
extern u64 target_020b3f68_pair();

void ov009_021dffdc_usa_point_update(void *arg0, void *arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    target_02037bd4((s32) arg0, arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x11168), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e1b80, s32 *, 0x98);
        point.y = VOL_FIELD(&target_021e1b80, s32 *, 0x9C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1121C)) = point;
    }
}
