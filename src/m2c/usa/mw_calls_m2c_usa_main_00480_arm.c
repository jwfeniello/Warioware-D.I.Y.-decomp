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


 target_0200d49c();
 target_0200f3f0();
 target_0200f6b4();
s32 target_0200eed4();
s32 target_0200eeec();

void main_0200f7c8_usa_m2c(void *arg0, s32 arg1) {
    target_0200f6b4(arg0, 0, 0, (s16) (0 - arg1), 0);
}

void main_0200f5a4_usa_m2c(s32 arg0, s32 arg1) {
    target_0200f3f0(arg0, 0, 0, 0, (s32) (s16) (0 - arg1));
    target_0200d49c(arg0 + 0x24);
}

u32 main_0200ffa0_usa_m2c(M2C_UNK *arg0, M2C_UNK *arg1) {
    if (M2C_FIELD(arg0, s32 *, 4) != M2C_FIELD(arg1, s32 *, 4)) {
        return 1U;
    }
    return 0U;
}

void main_0200f5e0_usa_m2c(s32 arg0, s16 arg1) {
    target_0200f3f0(arg0, 0, 0, arg1, 0);
    target_0200d49c(arg0 + 0x24);
}

void main_0200f790_usa_m2c(void *arg0, s16 arg1) {
    target_0200f6b4(arg0, 0, 0, arg1, 0);
}

s32 main_02010044_usa_m2c(void *arg0, void *arg1) {
    if ((u32) M2C_FIELD(arg0, u8 *, 0x18) > (u32) M2C_FIELD(arg1, u8 *, 0x18)) {
        return 1;
    }
    return 0;
}

void main_0200fd44_usa_m2c(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 8);
    if (arg1 != 0) {
        if (temp_r0 != 0) {
            return;
        }
        M2C_FIELD(arg0, s16 *, 0x14) = (s16) (M2C_FIELD(arg0, s16 *, 0x14) + (s16) (0 - target_0200eed4(arg1)));
        M2C_FIELD(arg0, s16 *, 0x16) = (s16) (M2C_FIELD(arg0, s16 *, 0x16) + (s16) (0 - target_0200eeec(arg1)));
        M2C_FIELD(arg0, s32 *, 8) = arg1;
        return;
    }
    if (temp_r0 == 0) {
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x14) = (s16) (M2C_FIELD(arg0, s16 *, 0x14) + target_0200eed4());
    M2C_FIELD(arg0, s16 *, 0x16) = (s16) (M2C_FIELD(arg0, s16 *, 0x16) + target_0200eeec(M2C_FIELD(arg0, s32 *, 8)));
    M2C_FIELD(arg0, s32 *, 8) = 0;
}

void main_0200f610_usa_m2c(s32 arg0, s32 arg1) {
    target_0200f3f0(arg0, 0, 0, 0, arg1);
    target_0200d49c(arg0 + 0x24);
}

void main_0200f580_usa_m2c(s32 arg0, s32 arg1) {
    target_0200f3f0(arg0, 0, 0, (s16) (0 - arg1), 0);
}

void main_0200f640_usa_m2c(s32 arg0, s32 arg1) {
    target_0200f3f0(arg0, 0, 0, (s16) (0 - arg1), arg1);
    target_0200d49c(arg0 + 0x24);
}

void main_0200f67c_usa_m2c(s32 arg0, s32 arg1) {
    target_0200f3f0(arg0, 0, 0, (s16) (0 - arg1), 0);
    target_0200d49c(arg0 + 0x24);
}

