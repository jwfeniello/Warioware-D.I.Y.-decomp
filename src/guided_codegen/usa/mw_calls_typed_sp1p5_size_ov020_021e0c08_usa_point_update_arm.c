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
extern M2C_UNK *target_021a2c54;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0a78;
extern M2C_UNK target_021a0a84;
extern M2C_UNK target_021a0a90;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a57a6;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e77e0;
extern M2C_UNK target_021e8074;
extern s32 target_01ff87cc();
extern s32 target_01ff87e8();
extern s32 target_01ffae74();
extern s32 target_020022b0();
extern s32 target_0200274c();
extern s32 target_02005b84();
extern s32 target_02005bb0();
extern s32 target_02005fb0();
extern s32 target_02006014();
extern s32 target_02007a24();
extern s32 target_02007a40();
extern s32 target_02007eb0();
extern s32 target_020086c4();
extern s32 target_02008ddc();
extern s32 target_02008e20();
extern s32 target_02008fac();
extern s32 target_02008fc8();
extern s32 target_0200a90c();
extern s32 target_0200aa2c();
extern s32 target_0200c3cc();
extern s32 target_0200d814();
extern s32 target_0200ea20();
extern s32 target_0200f274();
extern s32 target_02010eb0();
extern s32 target_020114b0();
extern s32 target_020116a4();
extern s32 target_020118bc();
extern s32 target_02012198();
extern s32 target_020123a0();
extern s32 target_0202a478();
extern s32 target_0202a48c();
extern s32 target_0202a688();
extern s32 target_0202c25c();
extern s32 target_020343f4();
extern s32 target_02034408();
extern s32 target_02037bd4();
extern s32 target_0208c230();
extern s32 target_02093140();
extern s32 target_020933e0();
extern s32 target_02093410();
extern s32 target_020934dc();
extern s32 target_020ab084();
extern s32 target_020b3f68();
extern s32 target_020b68d0();
extern s32 target_020c97d8;
extern s32 target_021a0ad0;
extern s32 target_021a2c44;
extern s32 target_021a2d24;
extern s32 target_021e089c();
extern s32 target_021e1980();
extern s32 target_021e32a8();
extern s32 target_021e32fc();
extern s32 target_021e3cc0();
extern s32 target_021e4034();
extern s32 target_021e41c4();
extern s32 target_021e4870();
extern s32 target_021e490c();
extern s32 target_021e4c80();
extern s32 target_021e4e04();
extern s32 target_021e4e28();
extern s32 target_021e790c;
extern s32 target_021e7a94;
extern u32 target_020c0b70;
extern u32 target_021a2c38;
extern u32 target_021a2c78;
extern u32 target_021a2c80;
extern u64 target_020b3f68_pair();
extern void *target_021a2c6c;

void ov020_021e0c08_usa_point_update(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    outgoing_0 = 0;
    target_02037bd4((s32) arg0, arg1, 0U, 1, outgoing_0);
    VOL_FIELD(arg0, s32 *, 0x6C90) = 0;
    target_0200f274(arg0 + 0x6C84, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e77e0, s32 *, 0x28);
        point.y = VOL_FIELD(&target_021e77e0, s32 *, 0x2C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x6D38)) = point;
    }
}
