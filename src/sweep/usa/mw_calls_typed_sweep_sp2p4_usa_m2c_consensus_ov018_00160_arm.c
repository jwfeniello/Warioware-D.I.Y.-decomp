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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK ** target_02012908(M2C_UNK **);
M2C_UNK ** target_02045da8(M2C_UNK **);
M2C_UNK ** target_02046c20(M2C_UNK **);
extern M2C_UNK target_0220a600;
extern M2C_UNK target_0220aa30;
extern M2C_UNK target_0220aa90;
extern M2C_UNK target_0220ab00;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
void * target_01ff81fc(void *);
void * target_02008c44(void *);
void * target_0203553c(void *, void *);
void * target_021e0a34(void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021eeb3c(void *);

void * ov018_021ec908_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_0220aa30;
    M2C_FIELD(arg0, M2C_UNK **, 0x2245C) = &target_0220ab00;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_0220aa90;
    target_021eeb3c(arg0);
    target_02046c20(((void *)arg0) + 0x1C2C0);
    target_02045da8(((void *)arg0) + 0x1BED0);
    target_02012898(((void *)arg0) + 0x1BD60);
    target_02005b70(((void *)arg0) + 0x1BD44);
    target_0200cd04(((void *)arg0) + 0x1BCA8);
    target_020b6020(((void *)arg0) + 0x1B104, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1B02C);
    target_020b6020(((void *)arg0) + 0x1A4AC, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1A3D4);
    target_020b6020(((void *)arg0) + 0x19124, 0xD, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1904C);
    target_020b6020(((void *)arg0) + 0x187AC, 6, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x186D4);
    target_020b6020(((void *)arg0) + 0x13204, 0x3B, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1312C);
    target_020b6020(((void *)arg0) + 0xE66C, 0x34, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xE594);
    target_020b6020(((void *)arg0) + 0xCE94, 0x10, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xCDBC);
    target_020b6020(((void *)arg0) + 0xCADC, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xCA04);
    target_020b6020(((void *)arg0) + 0xC724, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xC64C);
    target_020b6020(((void *)arg0) + 0xC1FC, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xC124);
    target_020b6020(((void *)arg0) + 0xBE44, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xBD6C);
    target_020b6020(((void *)arg0) + 0xB91C, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xB844);
    target_020b6020(((void *)arg0) + 0xAFA4, 6, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xAECC);
    target_020b6020(((void *)arg0) + 0xA90C, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xA834);
    target_021e0a34(((void *)arg0) + 0x25A8);
    target_02005b70(((void *)arg0) + 0x25A0);
    target_02005b70(((void *)arg0) + 0x2598);
    target_020b6020(((void *)arg0) + 0x2578, 4, 8, target_02005b70);
    target_02008c44(((void *)arg0) + 0x2564);
    target_02008c44(((void *)arg0) + 0x2550);
    target_02008c44(((void *)arg0) + 0x253C);
    target_02008c44(((void *)arg0) + 0x2528);
    target_02008c44(((void *)arg0) + 0x2514);
    target_02008c44(((void *)arg0) + 0x2500);
    target_01ff81fc(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_0220a600);
    return arg0;
}

void * ov018_021ecc1c_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_0220aa30;
    M2C_FIELD(arg0, M2C_UNK **, 0x2245C) = &target_0220ab00;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_0220aa90;
    target_021eeb3c(arg0);
    target_02046c20(((void *)arg0) + 0x1C2C0);
    target_02045da8(((void *)arg0) + 0x1BED0);
    target_02012898(((void *)arg0) + 0x1BD60);
    target_02005b70(((void *)arg0) + 0x1BD44);
    target_0200cd04(((void *)arg0) + 0x1BCA8);
    target_020b6020(((void *)arg0) + 0x1B104, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1B02C);
    target_020b6020(((void *)arg0) + 0x1A4AC, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1A3D4);
    target_020b6020(((void *)arg0) + 0x19124, 0xD, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1904C);
    target_020b6020(((void *)arg0) + 0x187AC, 6, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x186D4);
    target_020b6020(((void *)arg0) + 0x13204, 0x3B, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1312C);
    target_020b6020(((void *)arg0) + 0xE66C, 0x34, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xE594);
    target_020b6020(((void *)arg0) + 0xCE94, 0x10, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xCDBC);
    target_020b6020(((void *)arg0) + 0xCADC, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xCA04);
    target_020b6020(((void *)arg0) + 0xC724, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xC64C);
    target_020b6020(((void *)arg0) + 0xC1FC, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xC124);
    target_020b6020(((void *)arg0) + 0xBE44, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xBD6C);
    target_020b6020(((void *)arg0) + 0xB91C, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xB844);
    target_020b6020(((void *)arg0) + 0xAFA4, 6, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xAECC);
    target_020b6020(((void *)arg0) + 0xA90C, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xA834);
    target_021e0a34(((void *)arg0) + 0x25A8);
    target_02005b70(((void *)arg0) + 0x25A0);
    target_02005b70(((void *)arg0) + 0x2598);
    target_020b6020(((void *)arg0) + 0x2578, 4, 8, target_02005b70);
    target_02008c44(((void *)arg0) + 0x2564);
    target_02008c44(((void *)arg0) + 0x2550);
    target_02008c44(((void *)arg0) + 0x253C);
    target_02008c44(((void *)arg0) + 0x2528);
    target_02008c44(((void *)arg0) + 0x2514);
    target_02008c44(((void *)arg0) + 0x2500);
    target_01ff81fc(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_0220a600);
    target_02002878(arg0);
    return arg0;
}

