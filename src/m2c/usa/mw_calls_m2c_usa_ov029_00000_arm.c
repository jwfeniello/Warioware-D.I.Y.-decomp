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


 target_0208f6d8();

void ov029_021f2bf8_usa_m2c(void *arg0) {
    u32 var_r0;

    var_r0 = M2C_FIELD(arg0, u32 *, 0xEA70);
    if (var_r0 >= 0x34BC0U) {
        var_r0 = 0x34BC0;
    }
    if ((s32) var_r0 > 0x34BC0) {
        var_r0 = 0x34BC0;
    }
    target_0208f6d8((s32) var_r0, 0x34BC0);
}

void ov029_021f2a70_usa_m2c(s8 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = (s8) arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = (s8) arg2;
    }
}

