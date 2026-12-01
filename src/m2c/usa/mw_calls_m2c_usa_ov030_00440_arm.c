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


 target_02059fc8();
 target_0205a01c();
 target_0221bfb4();
 target_02221b5c();
 target_02222db4();
extern s32 target_022222f8();
extern s32 target_0225319c;
extern void *target_022531a0;

s32 ov030_02222774_usa_m2c(void) {
    s32 temp_r1;

    if ((s32) M2C_FIELD(&target_022531a0, s32 *, 4) <= 0) {
        return 1;
    }
    target_0205a01c();
    temp_r1 = M2C_FIELD(&target_022531a0, s32 *, 4) - 1;
    M2C_FIELD(&target_022531a0, s32 *, 4) = temp_r1;
    if (temp_r1 == 0) {
        target_02222db4();
    }
    return 1;
}

void ov030_022222dc_usa_m2c(void) {
    target_0225319c = 0;
    target_02221b5c();
}

void ov030_02222250_usa_m2c(s32 arg0) {
    s32 temp_r1;

    if (target_0225319c == 0) {
        return;
    }
    temp_r1 = arg0 * 0x30;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 0xC) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 0x10) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 0x14) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 0x18) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s8 *, 0x1C) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 4) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 8) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s8 *, 0x1D) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s16 *, 0x22) = 0;
}

s32 ov030_02222750_usa_m2c(void) {
    target_02059fc8();
    M2C_FIELD(&target_022531a0, s32 *, 4) = (s32) (M2C_FIELD(&target_022531a0, s32 *, 4) + 1);
    return 1;
}

void ov030_022226f0_usa_m2c(s32 arg0, M2C_UNK arg1) {
    u16 temp_r1;
    void *temp_r0;

    temp_r0 = (void *) target_022222f8();
    M2C_FIELD(temp_r0, u8 *, 0x1D) = (u8) M2C_FIELD(temp_r0, u8 *, 0x1E);
    temp_r1 = M2C_FIELD(temp_r0, u16 *, 0x22);
    if ((temp_r1 != 2) && (temp_r1 != 3) && (temp_r1 != 4)) {
        return;
    }
    target_0221bfb4(arg0, temp_r1, arg1);
}

