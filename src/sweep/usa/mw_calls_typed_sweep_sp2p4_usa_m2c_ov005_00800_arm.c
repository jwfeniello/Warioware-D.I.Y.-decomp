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
 target_02202f1c();
s32 target_02047940();
s32 target_02093410();

void ov005_022031d0_usa_m2c_sweep_sp2p4_natural(void *arg0) {
    s32 temp_r0;
    s32 var_r2;
    u32 temp_r0_2;

    temp_r0 = target_02047940(arg0 + 0x3738);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x3738) <= 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    temp_r0_2 = (u32) (M2C_FIELD(arg0, u8 *, 0x3740) << 0x1F) >> 0x1F;
    if ((temp_r0 != 0) && (temp_r0_2 != 0)) {
        return;
    }
    if ((var_r2 != 0) && (temp_r0_2 == 0)) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x376C) = 0;
    if (target_02047940(arg0 + 0x3738) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x28E42) != 0) {
            target_02202f1c(arg0, 1);
        } else {
            target_0200ea20(arg0 + 0x3714, 0);
        }
    }
    M2C_FIELD(arg0, u8 *, 0x28E42) = 0U;
}

s32 ov005_02203400_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s32 var_r0;

    if (M2C_FIELD(arg0, u8 *, 0x4BA7C) != 0) {
        if (target_02093410(((void *)arg0) + 0x4B1BC) == 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    return 0;
}

