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
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e17a0;
extern M2C_UNK target_021e2064;
extern M2C_UNK target_021e2074;
extern M2C_UNK target_021e2080;
extern M2C_UNK target_021e208c;
extern M2C_UNK target_021e209c;
extern M2C_UNK target_021e20cc;
extern M2C_UNK target_021e20d8;
extern M2C_UNK target_021e20e4;
extern M2C_UNK target_021e20f0;
extern s32 target_01ff8364();
extern s32 target_01ff8540();
extern s32 target_0200136c();
extern s32 target_02002298();
extern s32 target_0200274c();
extern s32 target_02003b50();
extern s32 target_02003e9c();
extern s32 target_02005ba4();
extern s32 target_02005f30();
extern s32 target_02005f8c();
extern s32 target_0200604c();
extern s32 target_020060b8();
extern s32 target_0200620c();
extern s32 target_02007f08();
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
extern s32 target_0200d75c();
extern s32 target_0200d814();
extern s32 target_0200e360();
extern s32 target_0200ea20();
extern s32 target_0200ee98();
extern s32 target_0200f274();
extern s32 target_0200f53c();
extern s32 target_02010eb0();
extern s32 target_020114b0();
extern s32 target_020118bc();
extern s32 target_02012198();
extern s32 target_02017b9c();
extern s32 target_02018318();
extern s32 target_02018384();
extern s32 target_020183a4();
extern s32 target_020183dc();
extern s32 target_0202876c();
extern s32 target_0202b1b0();
extern s32 target_0202c25c();
extern s32 target_02035678();
extern s32 target_02035ad4();
extern s32 target_02037bd4();
extern s32 target_020386ec();
extern s32 target_020387d4();
extern s32 target_02038880();
extern s32 target_020388fc();
extern s32 target_02039948();
extern s32 target_0203a2dc();
extern s32 target_0203ac8c();
extern s32 target_0203b2e8();
extern s32 target_0203b55c();
extern s32 target_0203cd4c();
extern s32 target_02043688();
extern s32 target_02043aa0();
extern s32 target_02043ae4();
extern s32 target_02088374();
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a5850;
extern s32 target_021df3d4();
extern s32 target_021e044c();
extern s32 target_021e053c();
extern s32 target_021e0dd8();
extern s32 target_021e0e64();
extern s32 target_021e0f88();
extern s32 target_021e1110();
extern s32 target_021e136c;
extern s32 target_021e13ac;
extern s32 target_021e146c;
extern s32 target_021e1a2c;
extern s32 target_021e1aec;
extern s32 target_021e1da4;
extern s32 target_021e1ea4;
extern s32 target_021e20ac;
extern s32 target_021e20bc;
extern s32 target_021e2104;
extern s32 target_021e2118;
extern s32 target_021e212c;
extern s32 target_021e2158;
extern s32 target_021e216c;
extern s32 target_021e217c;
extern s32 target_021e218c;
extern u8 target_021a2d4c;
extern u8 target_021a2d5f;

void ov006_021e0334_usa_point_update(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s8 outgoing_0;
    s32 temp_r0;
    s32 temp_r1;

    temp_r0 = VOL_FIELD(arg0, s32 *, 0x11BE4);
    switch (temp_r0) {
    case 0:
        target_0203b55c(arg0 + 0x5514, arg0 + 0x10B60, 0);
        break;
    case 1:
        target_0203b55c(arg0 + 0x5514, arg0 + 0x10B73, 0);
        target_021e1110((s32) arg0, (s32) (arg0 + 0x10B73));
        break;
    }
    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x5438), 2, 0x10, 8, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e17a0, s32 *, 0xE8);
        point.y = VOL_FIELD(&target_021e17a0, s32 *, 0xEC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x54EC)) = point;
    }
}
