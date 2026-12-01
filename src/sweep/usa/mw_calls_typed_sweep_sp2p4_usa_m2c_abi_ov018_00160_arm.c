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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK target_01ff81c4();
M2C_UNK target_0200138c();
M2C_UNK target_02005b54();
M2C_UNK target_02005b70();
M2C_UNK target_02008c18();
M2C_UNK target_0200feb4();
M2C_UNK target_02011758();
M2C_UNK target_02011f90();
M2C_UNK target_02012898();
M2C_UNK target_020346c0();
M2C_UNK target_02035084();
M2C_UNK target_02045d24();
M2C_UNK target_02046ad8();
M2C_UNK target_020b5f70();
M2C_UNK target_021de6f0();
extern M2C_UNK *target_021a2c20;
extern M2C_UNK target_0220a600;
extern M2C_UNK target_0220aa30;
extern M2C_UNK target_0220aa90;
extern M2C_UNK target_0220ab00;
extern u8 *target_021a2c1c;

void * ov018_021ec4d4_usa_m2c_abi_sweep_sp2p4_natural(void *arg0) {
    target_0200138c(arg0 + 0x2245C);
    target_02035084(arg0, &target_0220a600);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_0220aa30;
    M2C_FIELD(arg0, M2C_UNK **, 0x2245C) = &target_0220ab00;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_0220aa90;
    target_01ff81c4(arg0 + 0x24D8);
    target_02008c18(arg0 + 0x2500);
    target_02008c18(arg0 + 0x2514);
    target_02008c18(arg0 + 0x2528);
    target_02008c18(arg0 + 0x253C);
    target_02008c18(arg0 + 0x2550);
    target_02008c18(arg0 + 0x2564);
    target_020b5f70(arg0 + 0x2578, 4, 8, target_02005b54, target_02005b70);
    target_02005b54(arg0 + 0x2598);
    target_02005b54(arg0 + 0x25A0);
    target_021de6f0(arg0 + 0x25A8);
    target_0200feb4(arg0 + 0xA834);
    target_020b5f70(arg0 + 0xA90C, 4, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0xAECC);
    target_020b5f70(arg0 + 0xAFA4, 6, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0xB844);
    target_020b5f70(arg0 + 0xB91C, 3, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0xBD6C);
    target_020b5f70(arg0 + 0xBE44, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0xC124);
    target_020b5f70(arg0 + 0xC1FC, 3, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0xC64C);
    target_020b5f70(arg0 + 0xC724, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0xCA04);
    target_020b5f70(arg0 + 0xCADC, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0xCDBC);
    target_020b5f70(arg0 + 0xCE94, 0x10, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0xE594);
    target_020b5f70(arg0 + 0xE66C, 0x34, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x1312C);
    target_020b5f70(arg0 + 0x13204, 0x3B, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x186D4);
    target_020b5f70(arg0 + 0x187AC, 6, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x1904C);
    target_020b5f70(arg0 + 0x19124, 0xD, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x1A3D4);
    target_020b5f70(arg0 + 0x1A4AC, 8, 0x170, target_02011758, target_02012898);
    target_0200feb4(arg0 + 0x1B02C);
    target_020b5f70(arg0 + 0x1B104, 8, 0x170, target_02011758, target_02012898);
    target_02011f90(arg0 + 0x1BC84);
    target_02011758(arg0 + 0x1BD60);
    target_02045d24(arg0 + 0x1BED0);
    target_02046ad8(arg0 + 0x1C2C0);
    target_020346c0(arg0 + 0x1C5E4);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    target_021a2c20 = NULL;
    target_021a2c1c = NULL;
    M2C_FIELD(arg0, s32 *, 0x1C5CC) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C5D0) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C5D1) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C5D2) = 1;
    M2C_FIELD(arg0, s8 *, 0x1C5D3) = 0;
    M2C_FIELD(arg0, s8 *, 0x209E8) = 0;
    M2C_FIELD(arg0, s8 *, 0x209E9) = 0;
    M2C_FIELD(arg0, s32 *, 0x209EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x209F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x209F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x209F8) = 3;
    M2C_FIELD(arg0, s32 *, 0x209FC) = 2;
    M2C_FIELD(arg0, s8 *, 0x2244B) = 0;
    M2C_FIELD(arg0, s8 *, 0x22455) = 1;
    M2C_FIELD(arg0, s8 *, 0x22456) = 0;
    M2C_FIELD(arg0, s8 *, 0x22457) = 0;
    M2C_FIELD(arg0, s8 *, 0x22458) = 1;
    M2C_FIELD(arg0, s8 *, 0x22459) = 0;
    return arg0;
}

