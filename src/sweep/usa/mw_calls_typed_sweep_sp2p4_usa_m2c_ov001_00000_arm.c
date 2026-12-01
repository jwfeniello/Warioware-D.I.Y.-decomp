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
 target_0200138c();
 target_02005b54();
 target_02008c18();
 target_02008c44();
 target_0200feb4();
 target_02011f90();
 target_02035084();
 target_02046ad8();
 target_020b5f70();
M2C_UNK target_01ff81c4();
M2C_UNK target_01ff81fc();
M2C_UNK target_02011758();
M2C_UNK target_02012898();
extern M2C_UNK target_021e0690;
extern M2C_UNK target_021e0aa8;
extern M2C_UNK target_021e0b08;
extern M2C_UNK target_021e0b78;

void * ov001_021de4e0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x44A4);
    target_02035084(arg0, &target_021e0690);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e0aa8;
    M2C_FIELD(arg0, M2C_UNK **, 0x44A4) = &target_021e0b78;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e0b08;
    target_020b5f70(((void *)arg0) + 0x24D8, 5, 0x28, target_01ff81c4, target_01ff81fc);
    target_020b5f70(((void *)arg0) + 0x25A0, 5, 0x14, target_02008c18, target_02008c44);
    target_02008c18(((void *)arg0) + 0x2604);
    target_02008c18(((void *)arg0) + 0x2618);
    target_02005b54(((void *)arg0) + 0x262C);
    target_02005b54(((void *)arg0) + 0x2634);
    target_0200feb4(((void *)arg0) + 0x263C);
    target_020b5f70(((void *)arg0) + 0x2714, 0xB, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x36E4);
    target_020b5f70(((void *)arg0) + 0x37BC, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x3A9C);
    target_020b5f70(((void *)arg0) + 0x3B74, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x3E54);
    target_020b5f70(((void *)arg0) + 0x3F2C, 1, 0x170, target_02011758, target_02012898);
    target_02011f90(((void *)arg0) + 0x409C);
    target_02046ad8(((void *)arg0) + 0x4178);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s8 *, 0x4484) = 0;
    M2C_FIELD(arg0, s32 *, 0x4488) = 0;
    M2C_FIELD(arg0, s32 *, 0x448C) = 0x13E0;
    M2C_FIELD(arg0, s32 *, 0x4490) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x4498) = -1;
    M2C_FIELD(arg0, s32 *, 0x449C) = 0;
    M2C_FIELD(arg0, s32 *, 0x44A0) = 0x20;
    return arg0;
}

