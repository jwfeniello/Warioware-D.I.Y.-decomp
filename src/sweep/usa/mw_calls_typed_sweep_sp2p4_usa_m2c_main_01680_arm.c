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
 target_0200136c();
 target_02007f28();
 target_0200897c();
 target_0200aa84();
 target_02017100();
extern M2C_UNK target_020c1a88;
extern M2C_UNK target_020c1af8;
extern M2C_UNK target_020c1b0c;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_021a0a6c;
s32 target_0200ab08();

void main_02038d04_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 var_r0;
    s32 var_r1;

    target_02017100(((void *)arg0) + 0x22E4, M2C_FIELD((arg0 + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
        var_r0 = M2C_FIELD(&target_020c975c, s32 *, 0);
    } else {
        var_r0 = 0;
    }
    if (var_r0 & 0x300) {
        var_r1 = 8;
    } else {
        var_r1 = 1;
    }
    M2C_FIELD(arg0, s32 *, 0x2320) = var_r1;
}

void main_020399c8_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;

    target_0200136c(&target_020c1a88);
    temp_r6 = M2C_FIELD(arg0, s16 *, 0x16C) | 8;
    temp_r5 = target_0200aa84(((void *)arg0) + 0xC8);
    temp_r5_2 = target_0200ab08(((void *)arg0) + 0xC8);
    target_0200897c(temp_r6, &target_020c1af8, temp_r5 << 7, arg1 << 0xD, 0x2000, 1);
    target_02007f28(&target_021a0a6c, temp_r6, &target_020c1b0c, temp_r5_2 << 5, arg1 << 5, 0x20);
}

