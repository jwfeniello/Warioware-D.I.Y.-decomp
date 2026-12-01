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
 target_0200ea20();
 target_0200ee2c();
 target_0200f144();
 target_021e787c();
 target_021e896c();
extern s32 target_021a2c98;
extern s32 target_021a2ca8;

void ov012_021e37ac_usa_m2c_sweep_sp2p4_natural_s(void *arg0) {
    s32 temp_ip;
    s32 temp_r1;
    s32 var_lr;

    target_0200ea20(arg0 + 0x9A54, 1);
    target_0200ea20(arg0 + 0xC9C4, 1);
    temp_r1 = arg0 + 0x9A54;
    var_lr = 0;
    do {
        var_lr += 1;
        temp_ip = (var_lr * 0x170) + temp_r1;
        M2C_FIELD(temp_ip, u16 *, 0x164) = (u16) (M2C_FIELD(temp_ip, u16 *, 0x164) & ~0xF000);
        M2C_FIELD(temp_ip, u8 *, 0x20) = (u8) (M2C_FIELD(temp_ip, u8 *, 0x20) & ~0x80);
    } while (var_lr < 0xF);
    target_021a2ca8 = M2C_FIELD(arg0, s32 *, 0x1E800);
    M2C_FIELD(arg0, s32 *, 0x1E800) = -1;
    target_021a2c98 = target_021a2ca8 - 1;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    target_0200f144(arg0 + 0xB2C4, (target_021a2ca8 * 0x170) + temp_r1, 8, 4);
    target_021e896c(arg0, target_021a2ca8 - 1, 0);
    target_0200ee2c(arg0 + 0xCCA4, 0);
    target_0200ee2c(arg0 + 0xD05C, 0);
    M2C_FIELD(arg0, u8 *, 0x28B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x28B4) & ~0x80);
    target_0200ea20(arg0 + 0x3D54, 1);
    target_0200ea20(arg0 + 0x43EC, 0);
    target_021e787c(arg0);
}

