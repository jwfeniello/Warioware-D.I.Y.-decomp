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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2cd4;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ea6c4;
extern M2C_UNK target_021eb480;
extern M2C_UNK target_021f0db8;
extern M2C_UNK target_021f0e5c;
extern M2C_UNK target_021f0e84;
extern M2C_UNK target_021f0fb4;
extern M2C_UNK target_021f1094;
extern s16 target_021a2b76;
extern s32 target_0200136c();
extern s32 target_02002298();
extern s32 target_02005bbc();
extern s32 target_02005be0();
extern s32 target_02005f30();
extern s32 target_02005f8c();
extern s32 target_02007a58();
extern s32 target_02007eb0();
extern s32 target_020088e0();
extern s32 target_02008fac();
extern s32 target_0200c3cc();
extern s32 target_0200e814();
extern s32 target_0200ea20();
extern s32 target_0200eeec();
extern s32 target_0200ef44();
extern s32 target_0200f084();
extern s32 target_020116a4();
extern s32 target_02012198();
extern s32 target_0202a4b4();
extern s32 target_0202be60();
extern s32 target_0202c1a4();
extern s32 target_0202c25c();
extern s32 target_02038290();
extern s32 target_020388fc();
extern s32 target_0203b2e8();
extern s32 target_0203b55c();
extern s32 target_0208f6d8();
extern s32 target_0208f6e8();
extern s32 target_020b3f68();
extern s32 target_020c0b70;
extern s32 target_020c0b74;
extern s32 target_021a2c24;
extern s32 target_021a2c38;
extern s32 target_021a2c44;
extern s32 target_021a2c54;
extern s32 target_021a2c6c;
extern s32 target_021a2c70;
extern s32 target_021a2c78;
extern s32 target_021a2c80;
extern s32 target_021a2cac;
extern s32 target_021a5d24;
extern s32 target_021de8ec();
extern s32 target_021e27e0();
extern s32 target_021e4764();
extern s32 target_021e4cbc();
extern s32 target_021e4eb4();
extern s32 target_021e5214();
extern s32 target_021e5928();
extern s32 target_021e7c00();
extern s32 target_021e8618();
extern s32 target_021ea188();
extern s32 target_021ea1f0();
extern s32 target_021ea4b8();
extern u64 target_020b3f68_pair();
extern u8 target_021a2b5c;
extern u8 target_021a2b5d;
extern u8 target_021a2b62;
extern u8 target_021a2b71;
extern u8 target_021a2b73;
extern u8 target_021a2d4c;

void ov004_021e9efc_usa_point_update(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s8 outgoing_0;
    s32 temp_r1;
    s32 var_r1;
    u8 *var_r2;
    u8 temp_r0;

    target_0203b55c(arg0 + 0x3FA8, arg0 + 0xF5F4, 0);
    var_r2 = (u8*)&target_021a2d4c;
    if (var_r2 != NULL) {
        var_r1 = 0;
        do {
            temp_r0 = VOL_FIELD((arg0 + var_r1), u8 *, 0xF5F4);
            var_r1 += 1;
            *var_r2 = temp_r0;
            var_r2 += 1;
        } while (var_r1 < 0x13);
    }
    VOL_FIELD(arg0, s32 *, 0x23AA8) = 0x10;
    outgoing_0 = 1;
    target_02012198((s32) (arg0 + 0x239E0), 2, 0x10, 8, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021eb480, s32 *, 0xE0);
        point.y = VOL_FIELD(&target_021eb480, s32 *, 0xE4) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x23A94)) = point;
    }
}
