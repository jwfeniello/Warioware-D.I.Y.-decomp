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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_01ff81c4();
 target_01ff81fc();
 target_01ff82f0();
 target_01ff8398();
 target_01ff8724();
 target_01ff87cc();
 target_0200136c();
 target_02005ba4();
 target_02005f8c();
 target_02008e20();
 target_02008fe0();
 target_02009380();
 target_0200e4a4();
 target_0200ea20();
 target_0200ee2c();
 target_0200ee5c();
 target_0200ef78();
 target_0200f084();
 target_0200f144();
 target_0200f274();
 target_02011960();
 target_02012198();
 target_020176c4();
 target_0202efe4();
 target_0202f1a8();
 target_02030328();
 target_020376c4();
 target_02037970();
 target_02037ad4();
 target_02037bd4();
 target_02038290();
 target_020388fc();
 target_02038ca0();
 target_02039bd8();
 target_0203ac8c();
 target_0203b330();
 target_0203b350();
 target_0203b3d0();
 target_0203cd4c();
 target_021e7208();
 target_021e7318();
 target_021e74ec();
 target_021e75e4();
 target_021e787c();
 target_021e7ae0();
 target_021e7c8c();
 target_021e8460();
 target_021e87d4();
 target_021e896c();
 target_021e9488();
 target_021e94fc();
 target_021e95a0();
M2C_UNK * target_02030f94();
M2C_UNK * target_020315e4();
extern M2C_UNK *target_021cb850;
extern M2C_UNK target_0203a4c8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ecd00;
extern M2C_UNK target_021ef1d0;
extern M2C_UNK target_021ef33c;
extern M2C_UNK target_021ef34c;
extern s32 target_021a2c24;
extern s32 target_021a2c98;
extern s32 target_021a2ca8;
extern u8 target_021a2b66;
s32 target_0200aa84();
s32 target_0200c3cc();
s32 target_02031018();
s32 target_02031188();
s32 target_02031200();
s32 target_0203135c();
s32 target_02031458();

void ov012_021e613c_usa_point_update(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r2;

    VOL_FIELD(arg0, s8 *, 0x1E818) = 1;
    VOL_FIELD(arg0, s32 *, 0x44D0) = 0;
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0x268);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0x26C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x4520)) = point;
    }
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
}
