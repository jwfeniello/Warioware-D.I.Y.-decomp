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


 target_02009770();
 target_0200e360();
 target_0200ee2c();
 target_020172b0();
 target_02038110();
 target_02038bbc();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c96dc;
extern M2C_UNK target_021a0af8;

void main_02038ca0_usa_m2c(void *arg0) {
    target_02038bbc();
    target_02009770(&target_021a0af8, 0, 0, 0x330, 0x20, 3);
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
}

void main_02039834_usa_m2c(s32 arg0) {
    target_0200ee2c(arg0 + 0xD4C, 1);
}

void main_0203984c_usa_m2c(s32 arg0) {
    target_0200ee2c(arg0 + 0xD4C, 0);
}

void main_02039934_usa_m2c(s32 arg0) {
    target_0200e360(arg0 + 0xD4C);
}

void main_02038d8c_usa_m2c(void *arg0) {
    s32 var_ip;

    if (M2C_FIELD(arg0, u8 *, 0x24C5) != 0) {
        var_ip = -2;
    } else {
        var_ip = 2;
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) + var_ip);
    target_02038110(&target_020c96dc, -0x20, 0);
}

void main_02038cf0_usa_m2c(s32 arg0) {
    target_020172b0(arg0 + 0x22E4);
}

