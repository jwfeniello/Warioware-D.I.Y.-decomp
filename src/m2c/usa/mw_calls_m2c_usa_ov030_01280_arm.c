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


 target_0223d204();
 target_0223d224();
 target_022438d8();
extern void *target_022557a0;
extern void *target_022557a8;
s32 target_0208f7e8();

void ov030_0223c5c4_usa_m2c(void) {
    target_022438d8(&target_022557a8);
}

void ov030_0223be68_usa_m2c(s8 arg0) {
    s8 var_r1;

    M2C_FIELD(target_022557a0, s8 *, 0x1C) = arg0;
    if (arg0 == 2) {
        var_r1 = 4;
    } else {
        var_r1 = 6;
    }
    M2C_FIELD(target_022557a0, s8 *, 0x1D) = var_r1;
}

void ov030_0223bdf0_usa_m2c(s32 arg0) {
    s32 var_r0;
    s32 var_r1;
    s32 var_r4;

    var_r4 = M2C_FIELD(target_022557a0, u8 *, 0x1A) - arg0;
    if (var_r4 < 0) {
        var_r4 = 0 - var_r4;
    }
    if (var_r4 < 2) {
        var_r0 = 0;
    } else {
        var_r0 = 0x7F;
        if (var_r4 < 6) {
            var_r0 = target_0208f7e8(0x7F, 6 - var_r4);
        }
    }
    target_0223d204(var_r0);
    if (var_r4 < 2) {
        var_r1 = -0x100;
    } else if (var_r4 >= 6) {
        var_r1 = 0x100;
    } else {
        var_r1 = target_0208f7e8(0x200, 6 - var_r4) - 0x100;
    }
    target_0223d224(0xFFFF, var_r1);
}

