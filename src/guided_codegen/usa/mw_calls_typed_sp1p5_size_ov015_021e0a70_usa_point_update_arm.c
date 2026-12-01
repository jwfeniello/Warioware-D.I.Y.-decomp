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
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e3040;
extern M2C_UNK target_021e3138;
extern M2C_UNK target_021e3ac4;
extern M2C_UNK target_021e3ad0;
extern M2C_UNK target_021e3adc;
extern M2C_UNK target_021e3ae8;
extern M2C_UNK target_021e3b1c;
extern M2C_UNK target_021e3b28;
extern M2C_UNK target_021e3b34;
extern M2C_UNK target_021e3b40;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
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
extern s32 target_02007a58();
extern s32 target_02007eb0();
extern s32 target_020085c0();
extern s32 target_020088e0();
extern s32 target_02008ddc();
extern s32 target_02008dec();
extern s32 target_02008e20();
extern s32 target_02008fac();
extern s32 target_02009380();
extern s32 target_02009b20();
extern s32 target_0200aa2c();
extern s32 target_0200aff0();
extern s32 target_0200b288();
extern s32 target_0200b360();
extern s32 target_0200c2e0();
extern s32 target_0200c390();
extern s32 target_0200c3cc();
extern s32 target_0200e47c();
extern s32 target_0200e4a4();
extern s32 target_0200ea20();
extern s32 target_0200ee2c();
extern s32 target_0200ee5c();
extern s32 target_0200f084();
extern s32 target_0200f274();
extern s32 target_0200f388();
extern s32 target_0200f3b4();
extern s32 target_02010eb0();
extern s32 target_020114b0();
extern s32 target_020118bc();
extern s32 target_02011cc8();
extern s32 target_02011dbc();
extern s32 target_02011ddc();
extern s32 target_02012198();
extern s32 target_02016854();
extern s32 target_02017330();
extern s32 target_0202a4c8();
extern s32 target_0202a4d8();
extern s32 target_0202b26c();
extern s32 target_0202b2c0();
extern s32 target_0202be60();
extern s32 target_0202c25c();
extern s32 target_0202cfec();
extern s32 target_0202d284();
extern s32 target_0202da58();
extern s32 target_0202ed64();
extern s32 target_0202fd88();
extern s32 target_020307e8();
extern s32 target_020308d8();
extern s32 target_02030b08();
extern s32 target_0203566c();
extern s32 target_02035678();
extern s32 target_02035ad4();
extern s32 target_020375f0();
extern s32 target_02037bd4();
extern s32 target_02038290();
extern s32 target_020386ec();
extern s32 target_020388fc();
extern s32 target_02038cf0();
extern s32 target_02038d04();
extern s32 target_02038de4();
extern s32 target_02039d4c();
extern s32 target_0203a2dc();
extern s32 target_0203b2e8();
extern s32 target_0203b55c();
extern s32 target_02046ca8();
extern s32 target_02046d6c();
extern s32 target_020c0b68;
extern s32 target_020c0b6c;
extern s32 target_020c0b70;
extern s32 target_020c0b74;
extern s32 target_021a2760;
extern s32 target_021a2b8c;
extern s32 target_021a2bb4;
extern s32 target_021a2bbc;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c30;
extern s32 target_021a2c38;
extern s32 target_021a2c44;
extern s32 target_021a2c54;
extern s32 target_021a2c6c;
extern s32 target_021a2c70;
extern s32 target_021a2c78;
extern s32 target_021a2c80;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
extern s32 target_021a2cac;
extern s32 target_021b5d24;
extern s32 target_021cb86c;
extern s32 target_021dee74();
extern s32 target_021dfa90();
extern s32 target_021dfb9c();
extern s32 target_021e0a70();
extern s32 target_021e0d18();
extern s32 target_021e1088();
extern s32 target_021e13b8();
extern s32 target_021e13f8();
extern s32 target_021e1860();
extern s32 target_021e1954();
extern s32 target_021e19c0();
extern s32 target_021e1a2c();
extern s32 target_021e1a48();
extern s32 target_021e1c0c;
extern s32 target_021e1c8c;
extern s32 target_021e1d0c;
extern s32 target_021e1d8c;
extern s32 target_021e2dcc;
extern s32 target_021e3204;
extern s32 target_021e3584;
extern s32 target_021e3684;
extern s32 target_021e3af4;
extern s32 target_021e3b00;
extern s32 target_021e3b0c;
extern s32 target_021e3b54;
extern s32 target_021e3b68;
extern s32 target_021e3b7c;
extern s8 target_021a2b63;
extern u8 *target_021c5d24;
extern void *target_021cb850;

void ov015_021e0a70_usa_point_update(void *arg0) {
    s8 outgoing_0;

    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x1606C), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e3040, s32 *, 0x90);
        point.y = VOL_FIELD(&target_021e3040, s32 *, 0x94) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x16120)) = point;
    }
}
