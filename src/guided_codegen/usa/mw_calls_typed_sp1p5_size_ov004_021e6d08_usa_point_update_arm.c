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
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a2cd4;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ea6cc;
extern M2C_UNK target_021ea6fc;
extern M2C_UNK target_021ea77c;
extern M2C_UNK target_021eb480;
extern M2C_UNK target_021ee398;
extern M2C_UNK target_021f0db8;
extern s32 target_01ff8364();
extern s32 target_01ff84c8();
extern s32 target_01ff87fc();
extern s32 target_0200136c();
extern s32 target_0200274c();
extern s32 target_02005ba4();
extern s32 target_02005f8c();
extern s32 target_020079c0();
extern s32 target_02007a40();
extern s32 target_02007eb0();
extern s32 target_02008dec();
extern s32 target_0200906c();
extern s32 target_02009380();
extern s32 target_020095d4();
extern s32 target_0200aa2c();
extern s32 target_0200c390();
extern s32 target_0200c3cc();
extern s32 target_0200d814();
extern s32 target_0200d840();
extern s32 target_0200e560();
extern s32 target_0200ea20();
extern s32 target_0200ef78();
extern s32 target_020116a4();
extern s32 target_02012198();
extern s32 target_0202a29c();
extern s32 target_0202a328();
extern s32 target_0202a4d8();
extern s32 target_0202bff0();
extern s32 target_02035ad4();
extern s32 target_02037bd4();
extern s32 target_020386ec();
extern s32 target_020387d4();
extern s32 target_020388fc();
extern s32 target_0203a2dc();
extern s32 target_0203b2e8();
extern s32 target_02043ae4();
extern s32 target_0208f6e8();
extern s32 target_020b3f68();
extern s32 target_021a2760;
extern s32 target_021de6b0();
extern s32 target_021de738();
extern s32 target_021deb3c();
extern s32 target_021ded94();
extern s32 target_021dfe7c();
extern s32 target_021e4c04();
extern s32 target_021e4eb4();
extern s32 target_021e4f64();
extern s32 target_021e612c();
extern s32 target_021e6848();
extern s32 target_021ea290();
extern s32 target_021ea560();
extern u32 target_021a2d24;
extern u64 target_020b3f68_pair();
extern u8 target_021a2b5c;
extern u8 target_021a2b5d;
extern u8 target_021a2b62;
extern u8 target_021a2b73;

void ov004_021e6d08_usa_point_update(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;
    s32 temp_r1;
    u8 temp_r5;

    temp_r5 = target_021a2b5d;
    outgoing_0 = 0;
    target_02037bd4((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    temp_r0 = (s32) target_021ea560(arg0, temp_r5);
    VOL_FIELD(&target_021cad24, s32 *, 0xB48) = temp_r0;
    outgoing_0 = temp_r0;
    target_0202bff0(&target_021a2d24, (s32) &target_021b5d24, 0, 6, outgoing_0);
    if (VOL_FIELD(&target_021cad24, u8 *, 0xB08) != 0) {
        target_021e6848(arg0);
        return;
    }
    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x239E0), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021eb480, s32 *, 0x210);
        point.y = VOL_FIELD(&target_021eb480, s32 *, 0x214) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x23A94)) = point;
    }
}
