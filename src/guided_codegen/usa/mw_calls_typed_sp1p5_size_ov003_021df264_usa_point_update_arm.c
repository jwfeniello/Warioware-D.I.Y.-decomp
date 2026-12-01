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
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021dfa00;
extern M2C_UNK target_021dfdaa;
extern M2C_UNK target_021dfdac;
extern M2C_UNK target_021dffe8;
extern M2C_UNK target_021dfff4;
extern M2C_UNK target_021e0004;
extern M2C_UNK target_021e0010;
extern M2C_UNK target_021e0020;
extern M2C_UNK target_021e007c;
extern M2C_UNK target_021e0088;
extern s32 target_0200131c();
extern s32 target_0200136c();
extern s32 target_0200274c();
extern s32 target_02003b50();
extern s32 target_02003e9c();
extern s32 target_02005ba4();
extern s32 target_02005f30();
extern s32 target_02005f8c();
extern s32 target_0200604c();
extern s32 target_02007a58();
extern s32 target_02007eb0();
extern s32 target_020088e0();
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
extern s32 target_0200ea20();
extern s32 target_0200f084();
extern s32 target_02010eb0();
extern s32 target_020114b0();
extern s32 target_02011960();
extern s32 target_02012198();
extern s32 target_0202c25c();
extern s32 target_0202d3c4();
extern s32 target_02035678();
extern s32 target_02035ad4();
extern s32 target_02037bd4();
extern s32 target_02039948();
extern s32 target_02043688();
extern s32 target_02043aa0();
extern s32 target_02043ae4();
extern s32 target_02045e50();
extern s32 target_020b4174();
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2cbc;
extern s32 target_021a5850;
extern s32 target_021def6c();
extern s32 target_021defdc();
extern s32 target_021df3c0();
extern s32 target_021df570;
extern s32 target_021dfda8;
extern s32 target_021e0030;
extern s32 target_021e0040;
extern s32 target_021e0050;
extern s32 target_021e0068;
extern u64 target_020b4174_pair();

void ov003_021df264_usa_point_update(void *arg0, s32 arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    target_02037bd4((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x4798), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021dfa00, s32 *, 8);
        point.y = VOL_FIELD(&target_021dfa00, s32 *, 0xC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x484C)) = point;
    }
}
