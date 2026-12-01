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


 target_02005b84();
 target_02005bb0();
 target_021eef68();
s32 target_021e42cc();

void ov024_021eed50_usa_m2c(s32 arg0) {
    target_02005bb0(arg0 + 0x462FC, 0);
}

void ov024_021ec2bc_usa_m2c(void *arg0) {
    s32 var_r1;

    var_r1 = M2C_FIELD(arg0, s32 *, 0x411F8);
    if (var_r1 > 0x3E7) {
        var_r1 = 0x3E7;
    }
    target_021eef68(arg0, var_r1);
}

void ov024_021ee564_usa_m2c(s32 arg0) {
    target_02005b84(arg0 + 0x411C8, 0x1FF);
}

void ov024_021ec6d0_usa_m2c(s32 arg0) {
    s32 var_r1;

    if (target_021e42cc() != 0) {
        var_r1 = 0x1FC;
    } else {
        var_r1 = 0x1FD;
    }
    target_02005b84(arg0 + 0x411C8, var_r1);
}

