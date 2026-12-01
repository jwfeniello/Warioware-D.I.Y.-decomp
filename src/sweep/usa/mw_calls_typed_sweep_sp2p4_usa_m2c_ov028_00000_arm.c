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
 target_01ff81c4();
 target_0200138c();
 target_02005b54();
 target_02007930();
 target_02008c18();
 target_0200aa2c();
 target_0200dcd0();
 target_0200ea20();
 target_0200ee2c();
 target_0200feb4();
 target_02011758();
 target_02011f90();
 target_02012898();
 target_0201683c();
 target_020263b8();
 target_02035084();
 target_02037bd4();
 target_020b5f70();
 target_021de4e0();
 target_021df3c4();
extern M2C_UNK target_021dfaac;
extern M2C_UNK target_021dfcb4;
extern M2C_UNK target_021dfd14;
extern M2C_UNK target_021dfd84;
s32 target_020263a8();
s32 target_0202645c();

void * ov028_021de508_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x326C);
    target_02035084(arg0, &target_021dfaac);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfcb4;
    M2C_FIELD(arg0, M2C_UNK **, 0x326C) = &target_021dfd84;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021dfd14;
    target_01ff81c4(((void *)arg0) + 0x24D8);
    target_02008c18(((void *)arg0) + 0x2500);
    target_02007930(((void *)arg0) + 0x2514);
    target_0200feb4(((void *)arg0) + 0x2520);
    target_020b5f70(((void *)arg0) + 0x25F8, 1, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x2768);
    target_020b5f70(((void *)arg0) + 0x2840, 2, 0x170, target_02011758, target_02012898);
    target_0200dcd0(((void *)arg0) + 0x2B20);
    target_02011758(((void *)arg0) + 0x2BE8);
    target_02011758(((void *)arg0) + 0x2D58);
    target_0200feb4(((void *)arg0) + 0x2EC8);
    target_021de4e0(((void *)arg0) + 0x2FA0);
    target_021de4e0(((void *)arg0) + 0x307C);
    target_02011f90(((void *)arg0) + 0x3158);
    target_0201683c(((void *)arg0) + 0x3234);
    target_02005b54(((void *)arg0) + 0x3264);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x3240) = 0;
    M2C_FIELD(arg0, s32 *, 0x3260) = 0;
    M2C_FIELD(arg0, s32 *, 0x3244) = 0;
    M2C_FIELD(arg0, s32 *, 0x3248) = 0;
    M2C_FIELD(arg0, s32 *, 0x3254) = 0;
    return arg0;
}

void ov028_021df380_usa_m2c_sweep_sp2p4_byte(void *arg0, M2C_UNK arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_021df3c4(arg0, arg1);
    target_0200ee2c(((void *)arg0) + 0x2840, 0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
}

void ov028_021df880_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_020263a8() != 0) {
        target_020263b8();
        target_0200aa2c(((void *)arg0) + 0x2E20, (s16) (0x11 - target_0202645c()));
        target_0200ea20(((void *)arg0) + 0x2D58, 1);
        return;
    }
    target_0200ea20(((void *)arg0) + 0x2D58, 0);
}

