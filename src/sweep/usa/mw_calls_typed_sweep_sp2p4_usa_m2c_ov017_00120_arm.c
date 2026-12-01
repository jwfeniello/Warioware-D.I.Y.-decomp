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
 target_021f1524();
 target_021f1dd4();
 target_021f4ea4();
extern s32 target_021a2c88;
s32 target_02013704();
s32 target_02013918();
s32 target_02013b30();
s32 target_02013bf0();
s32 target_0201429c();
s32 target_0201463c();
s32 target_02014a8c();
s32 target_02014eb4();
s32 target_02015528();
s32 target_02015e9c();
s32 target_020163fc();

void ov017_021ee1f4_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_02013704(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee24c_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_02013918(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee2a4_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_02013b30(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee2fc_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_02013bf0(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee354_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_0201429c(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee3ac_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_0201463c(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee404_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_02014a8c(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee45c_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_02014eb4(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee764_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_02015528(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee7bc_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_02015e9c(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021ee814_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_020163fc(((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7)) == 0) {
        return;
    }
    target_021f1dd4(arg0);
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
}

void ov017_021eefa0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 var_r1;

    target_0200ea20(((void *)arg0) + 0x1C7D0, 0);
    target_021f1524(arg0, 0x28);
    if ((M2C_FIELD(arg0, s16 *, 0x2C62) == 6) && (M2C_FIELD(arg0, s32 *, 0x1CD94) != 2) && ((u32) M2C_FIELD(arg0, u32 *, 0x2648) >= 3U)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_0200ea20(((void *)arg0) + 0xE158, var_r1);
}

