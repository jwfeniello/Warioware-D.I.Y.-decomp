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
 target_02005b70();
 target_02008c18();
 target_02008c44();
 target_0200feb4();
 target_02011758();
 target_02011bc0();
 target_02011f90();
 target_02012898();
 target_020346c0();
 target_02035084();
 target_02039e10();
 target_0203a888();
 target_02045d24();
 target_02046ad8();
 target_020b5f70();
M2C_UNK target_02011b58();
M2C_UNK target_020129c0();
extern M2C_UNK target_021e358c;
extern M2C_UNK target_021e3878;
extern M2C_UNK target_021e38d8;
extern M2C_UNK target_021e3948;

void * ov013_021de4e0_usa_m2c_sweep_sp2p4_natural(void *arg0) {
    target_0200138c(arg0 + 0x1864C);
    target_02035084(arg0, &target_021e358c);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3878;
    M2C_FIELD(arg0, M2C_UNK **, 0x1864C) = &target_021e3948;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e38d8;
    target_01ff81c4(arg0 + 0x24D8);
    target_02008c18(arg0 + 0x2500);
    target_02008c18(arg0 + 0x2514);
    target_020b5f70(arg0 + 0x2528, 2, 0x14, target_02008c18, target_02008c44);
    target_020b5f70(arg0 + 0x2550, 4, 8, target_02005b54, target_02005b70);
    target_02005b54(arg0 + 0x2570);
    target_02005b54(arg0 + 0x2578);
    target_02005b54(arg0 + 0x2580);
    target_02011bc0(arg0 + 0x2588);
    target_020b5f70(arg0 + 0x2670, 2, 0x174, target_02011b58, target_020129c0);
    target_0200feb4(arg0 + 0x2958);
    target_020b5f70(arg0 + 0x2A30, 4, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x2FF0);
    target_020b5f70(arg0 + 0x30C8, 0x1B, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x5798);
    target_020b5f70(arg0 + 0x5870, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x5B50);
    target_020b5f70(arg0 + 0x5C28, 1, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x5D98);
    target_020b5f70(arg0 + 0x5E70, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x6150);
    target_020b5f70(arg0 + 0x6228, 1, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x6398);
    target_020b5f70(arg0 + 0x6470, 8, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x6FF0);
    target_020b5f70(arg0 + 0x70C8, 6, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x7968);
    target_020b5f70(arg0 + 0x7A40, 0x34, 0x170, target_02011758, target_02012898);
    target_02039e10(arg0 + 0xC500);
    target_02011f90(arg0 + 0xC690);
    target_02011758(arg0 + 0xC76C);
    target_02045d24(arg0 + 0xC8DC);
    target_02046ad8(arg0 + 0xCCCC);
    target_0203a888(arg0 + 0xCFD8);
    target_020346c0(arg0 + 0x1862C);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x18624) = 0;
    M2C_FIELD(arg0, s8 *, 0x18628) = 0;
    return arg0;
}

