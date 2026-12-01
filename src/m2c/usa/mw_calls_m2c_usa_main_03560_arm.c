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


 target_02087690();
 target_020880d0();
extern void *target_021d38f0;
s32 target_02088098();
s32 target_0208de10();
s32 target_0208deb8();

void * main_0208d75c_usa_m2c(void *arg0) {
    void *temp_r2;

    temp_r2 = target_021d38f0;
    target_021d38f0 = arg0;
    return temp_r2;
}

s32 main_0208dea0_usa_m2c(void) {
    if (target_0208deb8() == 0) {
        return 1;
    }
    return 0;
}

void main_0208de00_usa_m2c(s32 arg0) {
    target_02087690(arg0, 0);
}

u32 main_0208db34_usa_m2c(s32 arg0, s32 arg1) {
    s32 temp_r0_2;
    u32 temp_r0;
    u32 temp_r1;
    u32 temp_r5;

    temp_r0 = arg0 + arg1;
    temp_r5 = (arg0 + 3) & ~3;
    if (temp_r5 > temp_r0) {
        return 0U;
    }
    temp_r1 = temp_r0 - temp_r5;
    if (temp_r1 < 0x10U) {
        return 0U;
    }
    temp_r0_2 = target_02088098(temp_r5 + 0x10, temp_r1 - 0x10, 0);
    if (temp_r0_2 == 0) {
        return 0U;
    }
    if (target_0208de10(temp_r5, temp_r0_2) != 0) {
        return temp_r5;
    }
    target_020880d0(temp_r0_2);
    return 0U;
}

