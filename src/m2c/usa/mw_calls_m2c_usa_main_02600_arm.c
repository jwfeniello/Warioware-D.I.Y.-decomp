/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
#define gsimalloc target_020511fc
/* NAMES END */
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


 target_02050380();
 target_0206ac3c();
 target_0206acec();
 target_0206ad78();
 target_0206ae5c();
extern M2C_UNK target_020c5ab8;
extern M2C_UNK target_020c5ac4;
extern M2C_UNK target_020c5ad0;
extern M2C_UNK target_020c5adc;
extern s8 *target_020c5a00;
s32 gsimalloc();
s32 strncmp();

s32 main_0206b8f0_usa_m2c(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = gsimalloc(arg1);
    M2C_FIELD(arg0, s32 *, 0) = temp_r0;
    if (temp_r0 == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    return 1;
}

s32 main_0206a8a0_usa_m2c(void) {
    if (M2C_FIELD(&target_020c5a00, s32 *, 4) != -1) {
        return 1;
    }
    return 0;
}

void main_0206aef4_usa_m2c(s8 *arg0, s32 arg1) {
    *(arg0 + arg1) = 0;
    if (strncmp(arg0, &target_020c5ab8, 8) == 0) {
        target_0206ac3c(arg0, arg1);
        return;
    }
    if (strncmp(arg0, &target_020c5ac4, 9) == 0) {
        target_0206acec(arg0, arg1);
        return;
    }
    if (strncmp(arg0, &target_020c5ac4, 9) == 0) {
        target_0206acec(arg0, arg1);
        return;
    }
    if (strncmp(arg0, &target_020c5ad0, 8) == 0) {
        target_0206ad78(arg0, arg1);
        return;
    }
    if (strncmp(arg0, &target_020c5adc, 8) != 0) {
        return;
    }
    target_0206ae5c(arg0, arg1);
}

void main_0206ab44_usa_m2c(void) {
    target_02050380();
}

