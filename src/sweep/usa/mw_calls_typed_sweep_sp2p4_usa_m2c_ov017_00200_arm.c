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
 target_0200aa2c();
 target_0200d814();
 target_0200ea20();
 target_02011960();
 target_02031458();
extern M2C_UNK target_021cad24;
extern s32 target_021a2bcc;
extern s32 target_021a2c8c;

void ov017_021f3518_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x1DD84);
    switch (temp_r1) {
    case 1:
        target_02011960(((void *)arg0) + 0x94E8, 0U, 0U);
        return;
    case 2:
        target_02011960(((void *)arg0) + 0x94E8, 0U, 1U);
        return;
    case 4:
        target_02011960(((void *)arg0) + 0x94E8, 0U, 2U);
        return;
    case 8:
        target_02011960(((void *)arg0) + 0x94E8, 0U, 3U);
        return;
    case 16:
        target_02011960(((void *)arg0) + 0x94E8, 0U, 4U);
        return;
        return;
    }
}

void ov017_021f39f8_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_02031458(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c) <= 1) {
        target_02011960(((void *)arg0) + 0xCDD0, 0U, 4U);
        return;
    }
    target_02011960(((void *)arg0) + 0xCDD0, M2C_FIELD(arg0, u8 *, 0x1CDAA), 0U);
}

void ov017_021f3a64_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    M2C_UNK var_r5;
    s32 temp_r2;

    if ((M2C_FIELD(arg0, u8 *, 0x1CDA9) != 0) && (temp_r2 = M2C_FIELD(arg0, s32 *, 0x1DD60) * M2C_FIELD(arg0, s32 *, 0x1DD98), ((s32) ((s32) (temp_r2 + ((u32) (temp_r2 >> 0xB) >> 0x14)) >> 0xC) <= 0x40))) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    target_0200ea20(((void *)arg0) + 0xD220, var_r5);
    target_0200ea20(((void *)arg0) + 0xD390, var_r5);
    target_0200ea20(((void *)arg0) + 0xD500, var_r5);
    target_0200ea20(((void *)arg0) + 0xD670, var_r5);
}

void ov017_021f4250_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 var_r0;
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1DE00) * 4;
    if (M2C_FIELD(arg0, u8 *, 0x1DDFC) != 0) {
        var_r0 = temp_r0 + 0x48;
    } else {
        var_r0 = temp_r0 + 0x47;
    }
    target_0200d814(((void *)arg0) + 0xDD2C);
    target_0200aa2c(((void *)arg0) + 0xDDD0, var_r0);
}

void ov017_021f429c_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 var_r0;
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1DE30) * 4;
    if (M2C_FIELD(arg0, u8 *, 0x1DE2C) != 0) {
        var_r0 = temp_r0 + 0x48;
    } else {
        var_r0 = temp_r0 + 0x47;
    }
    target_0200d814(((void *)arg0) + 0xDD2C);
    target_0200aa2c(((void *)arg0) + 0xDDD0, var_r0);
}

void ov017_021f42e8_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 var_r0;
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1DE1C) * 4;
    if (M2C_FIELD(arg0, u8 *, 0x1DE18) != 0) {
        var_r0 = temp_r0 + 0x48;
    } else {
        var_r0 = temp_r0 + 0x47;
    }
    target_0200d814(((void *)arg0) + 0xDD2C);
    target_0200aa2c(((void *)arg0) + 0xDDD0, var_r0);
}

