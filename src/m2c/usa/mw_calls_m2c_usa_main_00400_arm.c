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


 target_02002878();
 target_0200d3d8();
 target_0200d4b4();
 target_020b68d0();

void main_0200d49c_usa_m2c(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) & ~1);
    target_0200d3d8();
}

void main_0200d480_usa_m2c(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) ((M2C_FIELD(arg0, u8 *, 8) & ~1) | 1);
    target_0200d3d8();
}

void main_0200d814_usa_m2c(void *arg0) {
    M2C_UNK sp0;
    s32 temp_r4;

    target_0200d4b4();
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x24);
    target_020b68d0(&sp0, 1);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - temp_r4);
}

void * main_0200db3c_usa_m2c(void *arg0) {
    M2C_UNK sp0;
    s32 temp_r4;

    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        temp_r4 = M2C_FIELD(arg0, s32 *, 4);
        target_020b68d0(&sp0, 1);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - temp_r4);
        target_02002878(M2C_FIELD(arg0, s32 *, 0));
    }
    return arg0;
}

void * main_0200dc54_usa_m2c(void *arg0) {
    M2C_UNK sp0;
    s32 temp_r4;

    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        temp_r4 = M2C_FIELD(arg0, s32 *, 4);
        target_020b68d0(&sp0, 1);
        M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - temp_r4);
        target_02002878(M2C_FIELD(arg0, s32 *, 0));
    }
    return arg0;
}

