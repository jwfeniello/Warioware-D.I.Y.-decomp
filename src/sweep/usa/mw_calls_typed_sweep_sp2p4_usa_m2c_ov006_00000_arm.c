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
 target_02008c18();
 target_0200dcd0();
 target_0200feb4();
 target_02011f90();
 target_020184f8();
 target_02035084();
 target_02039e10();
 target_0203a888();
 target_020b5f70();
extern M2C_UNK target_02011758;
extern M2C_UNK target_02012898;
extern M2C_UNK target_021e18e4;
extern M2C_UNK target_021e1bb8;
extern M2C_UNK target_021e1c18;
extern M2C_UNK target_021e1c88;

void * ov006_021de4e0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x11BF0);
    target_02035084(arg0, &target_021e18e4);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1bb8;
    M2C_FIELD(arg0, M2C_UNK **, 0x11BF0) = &target_021e1c88;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e1c18;
    target_01ff81c4(((void *)arg0) + 0x24D8);
    target_02008c18(((void *)arg0) + 0x2500);
    target_02008c18(((void *)arg0) + 0x2514);
    target_0200feb4(((void *)arg0) + 0x2528);
    target_020b5f70(((void *)arg0) + 0x2600, 7, 0x170, &target_02011758, &target_02012898);
    target_0200feb4(((void *)arg0) + 0x3010);
    target_020b5f70(((void *)arg0) + 0x30E8, 6, 0x170, &target_02011758, &target_02012898);
    target_0200feb4(((void *)arg0) + 0x3988);
    target_020b5f70(((void *)arg0) + 0x3A60, 3, 0x170, &target_02011758, &target_02012898);
    target_0200feb4(((void *)arg0) + 0x3EB0);
    target_020b5f70(((void *)arg0) + 0x3F88, 1, 0x170, &target_02011758, &target_02012898);
    target_0200feb4(((void *)arg0) + 0x40F8);
    target_020b5f70(((void *)arg0) + 0x41D0, 3, 0x170, &target_02011758, &target_02012898);
    target_0200feb4(((void *)arg0) + 0x4620);
    target_020b5f70(((void *)arg0) + 0x46F8, 4, 0x170, &target_02011758, &target_02012898);
    target_0200feb4(((void *)arg0) + 0x4CB8);
    target_020b5f70(((void *)arg0) + 0x4D90, 3, 0x170, &target_02011758, &target_02012898);
    target_0200dcd0(((void *)arg0) + 0x51E0);
    target_02039e10(((void *)arg0) + 0x52A8);
    target_02011f90(((void *)arg0) + 0x5438);
    target_0203a888(((void *)arg0) + 0x5514);
    target_020184f8(((void *)arg0) + 0x10B88);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x11BE4) = 0;
    M2C_FIELD(arg0, s8 *, 0x11BE1) = 0;
    return arg0;
}

