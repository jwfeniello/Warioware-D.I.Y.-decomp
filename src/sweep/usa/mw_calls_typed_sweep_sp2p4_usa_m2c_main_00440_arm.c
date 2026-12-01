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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_0200d75c();
 target_0200d814();
 target_0200e560();
s16 target_0200eed4();
s16 target_0200eeec();

void main_0200ee98_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 temp_r4;

    temp_r4 = target_0200eeec();
    M2C_FIELD(arg0, s16 *, 0x14) = target_0200eed4(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_r4;
    target_0200e560(arg0, 0, 0);
    target_0200d814(((void *)arg0) + 0x24);
}

void main_0200ef04_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 temp_r4;

    temp_r4 = target_0200eed4();
    target_0200e560(arg0, temp_r4, target_0200eeec(arg0));
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    target_0200d814(((void *)arg0) + 0x24);
}

void main_0200f084_usa_m2c_sweep_sp2p4_byte(void *arg0, s16 arg1, s32 arg2, u16 arg3, u8 arg4) {
    s16 temp_r8;
    s16 temp_r9;

    temp_r9 = target_0200eed4();
    temp_r8 = target_0200eeec(arg0);
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    target_0200e560(arg0, temp_r9, temp_r8);
    target_0200d814(((void *)arg0) + 0x24);
    target_0200d75c(((void *)arg0) + 0x24, 0U, -1, temp_r9, (s32) temp_r8, (s32) arg4);
    target_0200d75c(((void *)arg0) + 0x24, arg3, -1, arg1, arg2, 0);
    target_0200d75c(((void *)arg0) + 0x24, (u16) (arg3 + 1), -1, arg1, arg2, 0);
}

