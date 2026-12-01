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


 target_02043694();
 target_02044b0c();
 target_02045294();
 target_020454a4();
 target_02045c58();
extern M2C_UNK target_021a2760;
s32 target_0200c3cc();

void main_02044bc4_usa_m2c(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x13DC) = arg1;
    M2C_FIELD(arg0, s32 *, 0x13E0) = -1;
    target_02044b0c(arg0, target_0200c3cc(&target_021a2760, M2C_FIELD(arg0, s32 *, 0x13DC)));
}

void main_02044d28_usa_m2c(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 != 0) {
        if (arg2 != 0) {
            target_02045294(arg0, 2U);
        }
        if (arg3 == 0) {
            return;
        }
        target_020454a4(arg0, 2U);
        return;
    }
    if (arg2 != 0) {
        target_02045294(arg0, 3U);
    }
    if (arg3 == 0) {
        return;
    }
    target_020454a4(arg0, 3U);
}

void main_02043688_usa_m2c(void) {
    target_02043694();
}

s32 main_02044aac_usa_m2c(void *arg0) {
    s32 var_ip;
    s32 var_lr;
    u32 temp_r4;

    var_ip = 1;
    var_lr = 0;
    temp_r4 = (u32) (M2C_FIELD(arg0, u8 *, 0x1400) << 0x1E) >> 0x1F;
    if ((temp_r4 != 0) && ((s32) M2C_FIELD(arg0, s8 *, 0x13F1) < (s32) M2C_FIELD(arg0, u8 *, 0x13F2))) {
        var_lr = 1;
    }
    if ((var_lr == 0) && ((temp_r4 != 0) || ((s32) M2C_FIELD(arg0, s8 *, 0x13F1) <= 0))) {
        var_ip = 0;
    }
    return var_ip;
}

void main_02044db0_usa_m2c(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s16 *, 0x13FC) <= (s32) M2C_FIELD(arg0, s16 *, 0x13FA)) && ((s32) M2C_FIELD(arg0, s16 *, 0x13FE) <= 0)) {
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x1400) = (u8) (M2C_FIELD(arg0, u8 *, 0x1400) | 8);
    M2C_FIELD(arg0, s8 *, 0x13F3) = 0;
    target_02045c58(arg0);
    M2C_FIELD(arg0, s16 *, 0x13FE) = 0;
}

