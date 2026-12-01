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
 target_02001c34();
 target_0200dcd0();
 target_0200feb4();
 target_02011f90();
 target_02035084();
 target_020b5f70();
 target_021de4e0();
extern M2C_UNK target_01ff81c4;
extern M2C_UNK target_01ff81fc;
extern M2C_UNK target_02008c18;
extern M2C_UNK target_02008c44;
extern M2C_UNK target_02011758;
extern M2C_UNK target_02012898;
extern M2C_UNK target_021e2a34;
extern M2C_UNK target_021e3200;
extern M2C_UNK target_021e3260;
extern M2C_UNK target_021e32d0;

void * ov000_021de508_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x983C);
    target_02035084(arg0, &target_021e2a34);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3200;
    M2C_FIELD(arg0, M2C_UNK **, 0x983C) = &target_021e32d0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e3260;
    target_020b5f70(((void *)arg0) + 0x24E8, 0x19, 0x28, &target_01ff81c4, &target_01ff81fc);
    target_020b5f70(((void *)arg0) + 0x28D0, 0x27, 0x14, &target_02008c18, &target_02008c44);
    target_0200feb4(((void *)arg0) + 0x2BE8);
    target_020b5f70(((void *)arg0) + 0x2CC0, 0x24, 0x170, &target_02011758, &target_02012898);
    target_0200feb4(((void *)arg0) + 0x6080);
    target_020b5f70(((void *)arg0) + 0x6158, 0x20, 0x170, &target_02011758, &target_02012898);
    target_0200feb4(((void *)arg0) + 0x8F58);
    target_020b5f70(((void *)arg0) + 0x9030, 1, 0x170, &target_02011758, &target_02012898);
    target_0200dcd0(((void *)arg0) + 0x91A0);
    target_02011f90(((void *)arg0) + 0x9268);
    target_021de4e0(((void *)arg0) + 0x9644);
    target_021de4e0(((void *)arg0) + 0x9720);
    target_02001c34(((void *)arg0) + 0x97FC);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24DC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2BDC) = 0;
    return arg0;
}

