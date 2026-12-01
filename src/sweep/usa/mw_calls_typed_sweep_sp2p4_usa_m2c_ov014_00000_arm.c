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
 target_01ff81fc();
 target_0200138c();
 target_02008c18();
 target_02008c44();
 target_0200aa2c();
 target_0200feb4();
 target_02011758();
 target_02011bc0();
 target_02011f90();
 target_02012898();
 target_0201683c();
 target_02035084();
 target_02039e10();
 target_0203a888();
 target_02045d24();
 target_02046ad8();
 target_020b5f70();
M2C_UNK target_02011b58();
M2C_UNK target_020129c0();
extern M2C_UNK target_021e2dc4;
extern M2C_UNK target_021e3170;
extern M2C_UNK target_021e31d0;
extern M2C_UNK target_021e3240;
extern s32 target_021a2c18;

void * ov014_021de4e0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x1296C);
    target_02035084(arg0, &target_021e2dc4);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3170;
    M2C_FIELD(arg0, M2C_UNK **, 0x1296C) = &target_021e3240;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e31d0;
    target_01ff81c4(((void *)arg0) + 0x24D8);
    target_01ff81c4(((void *)arg0) + 0x2500);
    target_020b5f70(((void *)arg0) + 0x2528, 4, 0x28, target_01ff81c4, target_01ff81fc);
    target_02008c18(((void *)arg0) + 0x25C8);
    target_020b5f70(((void *)arg0) + 0x25DC, 2, 0x14, target_02008c18, target_02008c44);
    target_02008c18(((void *)arg0) + 0x2604);
    target_02008c18(((void *)arg0) + 0x2618);
    target_02011bc0(((void *)arg0) + 0x262C);
    target_020b5f70(((void *)arg0) + 0x2714, 2, 0x174, target_02011b58, target_020129c0);
    target_0200feb4(((void *)arg0) + 0x29FC);
    target_020b5f70(((void *)arg0) + 0x2AD4, 4, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x3094);
    target_020b5f70(((void *)arg0) + 0x316C, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x344C);
    target_020b5f70(((void *)arg0) + 0x3524, 3, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x3974);
    target_020b5f70(((void *)arg0) + 0x3A4C, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x3D2C);
    target_020b5f70(((void *)arg0) + 0x3E04, 9, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x4AF4);
    target_020b5f70(((void *)arg0) + 0x4BCC, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x4EAC);
    target_020b5f70(((void *)arg0) + 0x4F84, 0xB, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x5F54);
    target_020b5f70(((void *)arg0) + 0x602C, 4, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x65EC);
    target_020b5f70(((void *)arg0) + 0x66C4, 1, 0x170, target_02011758, target_02012898);
    target_02039e10(((void *)arg0) + 0x6834);
    target_02011f90(((void *)arg0) + 0x69C4);
    target_02011758(((void *)arg0) + 0x6AA0);
    target_02045d24(((void *)arg0) + 0x6C10);
    target_02046ad8(((void *)arg0) + 0x7000);
    target_0201683c(((void *)arg0) + 0x730C);
    target_0203a888(((void *)arg0) + 0x7318);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x12964) = -1;
    M2C_FIELD(arg0, s32 *, 0x12968) = 0;
    return arg0;
}

void ov014_021dfd2c_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    if (target_021a2c18 != 0) {
        target_0200aa2c(((void *)arg0) + 0x678C, (s16) (target_021a2c18 + 0x4B));
    }
    M2C_FIELD(arg0, u8 *, 0x66F0) = (u8) ((M2C_FIELD(arg0, u8 *, 0x66F0) & ~1) | 1);
}

