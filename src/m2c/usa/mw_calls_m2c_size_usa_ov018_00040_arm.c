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


 target_02005950();
 target_021de4e0();
extern M2C_UNK target_020c97d8;
s16 target_021e6d90();
s32 target_020b3f68();
u32 target_021eb670();

u32 ov018_021e6d0c_usa_m2c(void *arg0, void *arg1) {
    s32 sp0;
    u32 var_r0;
    u8 temp_r5;

    var_r0 = (u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F;
    if (var_r0 != 0) {
        temp_r5 = M2C_FIELD(arg1, u8 *, 0x1E);
        target_02005950(&target_020c97d8, temp_r5);
        sp0 = target_020b3f68(target_021e6d90(arg1, temp_r5) + 0x21, 0xD) - M2C_FIELD(arg0, s32 *, 0x2B774);
        target_021de4e0(&sp0, 0, 4 - M2C_FIELD(arg0, s32 *, 0x2B774));
        var_r0 = target_021eb670(arg0, sp0);
    }
    return var_r0;
}

void ov018_021e7060_usa_m2c(s32 arg0) {
    s32 temp_r3;
    s32 var_ip;
    u8 temp_r1;

    var_ip = 0;
    do {
        temp_r3 = (var_ip * 0x170) + (arg0 + 0xB08C);
        temp_r1 = M2C_FIELD(temp_r3, u8 *, 0x40);
        var_ip += 1;
        M2C_FIELD(temp_r3, s8 *, 0x40) = (s8) ((temp_r1 & ~1) | 1);
    } while (var_ip < 0x7F);
}

