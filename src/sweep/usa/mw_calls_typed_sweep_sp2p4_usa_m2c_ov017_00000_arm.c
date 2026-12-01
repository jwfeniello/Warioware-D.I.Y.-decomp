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
 target_02005ba4();
 target_02005be0();
 target_0200aa2c();
 target_0200ea20();
 target_0200ee2c();
 target_0200ef44();
 target_0200f084();
 target_0201168c();
 target_02037cb4();
 target_02039d3c();
 target_021f1dd4();
 target_021f4ea4();
extern M2C_UNK target_021ffa28;
extern M2C_UNK target_021ffb28;
extern M2C_UNK target_021ffc28;
extern u32 target_021a2c94;

void ov017_021e47fc_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 temp_r0;

    M2C_FIELD(arg0, s8 *, 0x24C4) = 1;
    target_0200ea20(((void *)arg0) + 0x9098, 0);
    target_0200ee2c(((void *)arg0) + 0x8F28, 0);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x2C62);
    if ((temp_r0 != 5) && (temp_r0 != 6) && (temp_r0 != 7)) {
        return;
    }
    target_0200ee2c(((void *)arg0) + 0x9208, 1);
}

void ov017_021e485c_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 temp_r0;

    M2C_FIELD(arg0, s8 *, 0x24C4) = 0;
    target_0200ea20(((void *)arg0) + 0x9098, 1);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x2C62);
    if ((temp_r0 != 5) && (temp_r0 != 6) && (temp_r0 != 7)) {
        return;
    }
    target_0200ee2c(((void *)arg0) + 0x9208, 1);
}

void ov017_021e6cec_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x1CD94);
    if ((temp_r1 != 3) && (temp_r1 != 0x13)) {
        return;
    }
    target_02005be0(((void *)arg0) + 0x2B6C, 0);
}

void ov017_021e7378_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 temp_r0;

    target_021f1dd4();
    target_021f4ea4(arg0);
    M2C_FIELD(arg0, s32 *, 0x1CD94) = 0;
    target_02037cb4(arg0, target_0201168c(((void *)arg0) + 0x3AFC, M2C_FIELD(arg0, s16 *, 0x3BD2)), 0);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x3BD2);
    switch (temp_r0) {
    default:
        break;
    case 0:
    case 3:
    case 6:
        M2C_FIELD(arg0, M2C_UNK **, 0x1DE48) = &target_021ffa28;
        break;
    case 1:
    case 4:
    case 7:
        M2C_FIELD(arg0, M2C_UNK **, 0x1DE48) = &target_021ffb28;
        break;
    case 2:
        M2C_FIELD(arg0, M2C_UNK **, 0x1DE48) = &target_021ffc28;
        break;
    }
    target_02005ba4(((void *)arg0) + 0x2B64, 5);
    target_02039d3c(arg0);
}

void ov017_021e77ec_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r4;
    u8 temp_r2;

    temp_r2 = M2C_FIELD(arg0, u8 *, 0x1CD9C);
    var_r4 = 0;
    if (temp_r2 == 0) {
        var_r1 = 1;
        if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
            var_r1 = 0;
        }
        if ((var_r1 != 0) && (M2C_FIELD(arg0, s16 *, 0x5DF6) == 4)) {
            var_r4 = 1;
        }
    }
    if (temp_r2 != 0) {
        var_r1_2 = 1;
        if ((target_021a2c94 != 2) && (target_021a2c94 != 5)) {
            var_r1_2 = 0;
        }
        if ((var_r1_2 != 0) && (M2C_FIELD(arg0, s16 *, 0x5DF6) == 4)) {
            var_r4 = 2;
        }
    }
    target_02037cb4(arg0, target_0201168c(((void *)arg0) + 0x5D20, M2C_FIELD(arg0, s16 *, 0x5DF6)), var_r4);
    target_02005ba4(((void *)arg0) + 0x2B64, 5);
    target_02039d3c(arg0);
}

void ov017_021e7b9c_usa_m2c_sweep_sp2p4_natural(void *arg0, void *arg1) {
    void *temp_r4;

    temp_r4 = arg0 + 0xDD08;
    target_0200ea20(arg0 + 0x1C7D0, 1);
    target_0200aa2c(arg0 + 0x1C898, M2C_FIELD(arg1, s16 *, 0x140));
    target_0200ef44(arg0 + 0x1C7D0, (s16) ((s16) (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)) + 0x80), (s16) ((s16) (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)) + 0xD0));
    target_0200f084(arg0 + 0x1C7D0, M2C_FIELD(temp_r4, s16 *, 0x14), (s16) (M2C_FIELD(temp_r4, s16 *, 0x16) - 0x16), 0x18, 4);
}

