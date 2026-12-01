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
 target_01ff8398();
 target_02005ba4();
 target_02005be0();
 target_0200aa2c();
 target_0200ea20();
 target_0200ee2c();
 target_02011960();
 target_020168f8();
 target_02039814();
 target_021ea0ec();
 target_021eae58();
 target_021eaeac();
 target_021eaf3c();
 target_021eb4fc();
extern M2C_UNK target_021a2760;
extern s32 target_021a2c48;
s32 target_0200c3cc();
s32 target_020b3f68();
s32 target_021ec084();

void ov018_021ea080_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_02005ba4(((void *)arg0) + 0x2347C, 6);
    target_02039814(arg0, target_0200c3cc(&target_021a2760, 0x130063));
    target_021ea0ec(arg0);
    target_0200aa2c(((void *)arg0) + 0x51F4, (s16) ((target_021a2c48 * 3) + 0x114));
}

void ov018_021ea0ec_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_02005be0(((void *)arg0) + 0x23484, 0);
    M2C_FIELD(arg0, s32 *, 0x2BF18) = -1;
    M2C_FIELD(arg0, s32 *, 0x2BF1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2BF20) = 0;
    M2C_FIELD(arg0, u8 *, 0x2DB8) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2DB8) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x2F2C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2F2C) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x3FD8) = (u8) (M2C_FIELD(arg0, u8 *, 0x3FD8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x4148) = (u8) (M2C_FIELD(arg0, u8 *, 0x4148) & ~1);
    M2C_FIELD(arg0, u8 *, 0x42B8) = (u8) (M2C_FIELD(arg0, u8 *, 0x42B8) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3E68) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3E68) & ~1) | 1);
    target_021eaf3c(arg0);
    target_01ff8398(((void *)arg0) + 0x2BE78, 0);
    target_020168f8(((void *)arg0) + 0x2BE6C);
    M2C_FIELD(arg0, s32 *, 0x2B744) = 4;
    target_021eb4fc(arg0);
}

void ov018_021eadfc_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200aa2c(((void *)arg0) + 0x51F4, (s16) ((target_021a2c48 * 3) + 0x114));
    M2C_FIELD(arg0, s16 *, 0x4E62) = (s16) (((target_021a2c48 + M2C_FIELD(arg0, s32 *, 0x2B774)) * 0xD) - 0xC);
}

void ov018_021eb160_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_r1;

    temp_r0 = target_020b3f68(M2C_FIELD(arg0, s32 *, 0x2BE60) * 0xC0, 0xF0);
    M2C_FIELD(arg0, s16 *, 0x6508) = (s16) (((s32) (temp_r0 + ((u32) (temp_r0 >> 0xB) >> 0x14)) >> 0xC) + 0x20);
    temp_r0_2 = target_020b3f68(M2C_FIELD(arg0, s32 *, 0x2BE60) * 0xC0, 0xF0);
    M2C_FIELD(arg0, s16 *, 0xA898) = (s16) (((s32) (temp_r0_2 + ((u32) (temp_r0_2 >> 0xB) >> 0x14)) >> 0xC) + 0x20);
    temp_r0_3 = target_020b3f68((M2C_FIELD(arg0, s32 *, 0x2BE60) - (M2C_FIELD(arg0, s32 *, 0x2B74C) * 0x7800)) * 0x180, 0xF0);
    M2C_FIELD(arg0, s16 *, 0x5E70) = (s16) (((s32) (temp_r0_3 + ((u32) (temp_r0_3 >> 0xB) >> 0x14)) >> 0xC) + 0x18);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2BE60) >= 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_0200ea20((s32) (((void *)arg0) + 0xA884), var_r1);
}

void ov018_021eb444_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_021ec084() == 0) {
        return;
    }
    target_0200ea20(((void *)arg0) + 0x25EC, 0);
    target_0200ea20(((void *)arg0) + 0x3E3C, 0);
    target_0200ea20(((void *)arg0) + 0x39EC, 0);
    target_0200ea20(((void *)arg0) + 0x3B5C, 0);
    target_02011960(((void *)arg0) + 0x359C, 0U, 1);
    target_021eae58(arg0, 1);
    target_021eaeac(arg0, 1);
    M2C_FIELD(arg0, s32 *, 0x3690) = 0;
    M2C_FIELD(arg0, s32 *, 0x3800) = 0;
    M2C_FIELD(arg0, s32 *, 0x3970) = 0;
    target_0200aa2c(((void *)arg0) + 0xAD9C, -1);
    target_0200ea20((s32) (((void *)arg0) + 0xAE44), 0);
}

void ov018_021ebfec_usa_m2c_sweep_sp2p4_byte(void *arg0, s8 arg1) {
    M2C_UNK var_r1;

    M2C_FIELD(arg0, s8 *, 0x2B779) = arg1;
    if (!(arg1 & 0xFF)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_0200ee2c(((void *)arg0) + 0x32BC, var_r1);
}

