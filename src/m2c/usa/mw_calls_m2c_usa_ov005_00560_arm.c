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


 target_020263b8();
 target_020266d4();
 target_0203b330();
 target_021f8284();
 target_021f8304();
 target_021f84b0();
 target_021f8c80();
 target_021fee74();
 target_021ffffc();
extern s32 target_021a2b84;
extern s32 target_021a2bc8;
extern s8 target_021a2b5f;

void ov005_021f8c70_usa_m2c(void *arg0) {
    target_021f8c80(arg0, 1);
}

void ov005_021f93dc_usa_m2c(void *arg0) {
    target_0203b330(M2C_FIELD(arg0, s32 *, 0x22BD8));
}

void ov005_021f8528_usa_m2c(void *arg0) {
    target_020266d4(target_020263b8(), target_021a2b84 + (target_021a2bc8 * 5));
    target_021ffffc(arg0);
    target_021a2b5f = 1;
    target_021f8284(arg0);
    target_021fee74(arg0, 1);
    target_021f8304(arg0);
    target_021f84b0(arg0);
}

void ov005_021f93f0_usa_m2c(void *arg0) {
    target_021f8c80(arg0, 1);
}

s32 ov005_021fa288_usa_m2c(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x25F4) != 0) && (M2C_FIELD(arg0, s32 *, 0x25E4) == 2) && (M2C_FIELD(arg0, s32 *, 0x25EC) == 0)) {
        return 1;
    }
    return 0;
}

