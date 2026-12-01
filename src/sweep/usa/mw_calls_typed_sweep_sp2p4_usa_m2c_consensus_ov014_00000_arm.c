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
M2C_UNK ** target_0203aa6c(M2C_UNK **);
M2C_UNK ** target_02045da8(M2C_UNK **);
M2C_UNK ** target_02046c20(M2C_UNK **);
extern M2C_UNK target_021e2dc4;
extern M2C_UNK target_021e3170;
extern M2C_UNK target_021e31d0;
extern M2C_UNK target_021e3240;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
s32 target_020129c0(void *);
s32 target_02012a18(void *);
s32 target_0203a420(void *);
void * target_01ff81fc(void *);
void * target_02008c44(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021dfc24(void *);

void * ov014_021de804_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3170;
    M2C_FIELD(arg0, M2C_UNK **, 0x1296C) = &target_021e3240;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e31d0;
    target_021dfc24(arg0);
    target_0203aa6c(((void *)arg0) + 0x7318);
    target_02046c20(((void *)arg0) + 0x7000);
    target_02045da8(((void *)arg0) + 0x6C10);
    target_02012898(((void *)arg0) + 0x6AA0);
    target_02005b70(((void *)arg0) + 0x6A84);
    target_0200cd04(((void *)arg0) + 0x69E8);
    target_0203a420(((void *)arg0) + 0x6834);
    target_020b6020(((void *)arg0) + 0x66C4, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x65EC);
    target_020b6020(((void *)arg0) + 0x602C, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5F54);
    target_020b6020(((void *)arg0) + 0x4F84, 0xB, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x4EAC);
    target_020b6020(((void *)arg0) + 0x4BCC, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x4AF4);
    target_020b6020(((void *)arg0) + 0x3E04, 9, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3D2C);
    target_020b6020(((void *)arg0) + 0x3A4C, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3974);
    target_020b6020(((void *)arg0) + 0x3524, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x344C);
    target_020b6020(((void *)arg0) + 0x316C, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3094);
    target_020b6020(((void *)arg0) + 0x2AD4, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x29FC);
    target_020b6020(((void *)arg0) + 0x2714, 2, 0x174, target_020129c0);
    target_02012a18(((void *)arg0) + 0x262C);
    target_02008c44(((void *)arg0) + 0x2618);
    target_02008c44(((void *)arg0) + 0x2604);
    target_020b6020(((void *)arg0) + 0x25DC, 2, 0x14, target_02008c44);
    target_02008c44(((void *)arg0) + 0x25C8);
    target_020b6020(((void *)arg0) + 0x2528, 4, 0x28, target_01ff81fc);
    target_01ff81fc(((void *)arg0) + 0x2500);
    target_01ff81fc(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021e2dc4);
    return arg0;
}

void * ov014_021dea80_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3170;
    M2C_FIELD(arg0, M2C_UNK **, 0x1296C) = &target_021e3240;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e31d0;
    target_021dfc24(arg0);
    target_0203aa6c(((void *)arg0) + 0x7318);
    target_02046c20(((void *)arg0) + 0x7000);
    target_02045da8(((void *)arg0) + 0x6C10);
    target_02012898(((void *)arg0) + 0x6AA0);
    target_02005b70(((void *)arg0) + 0x6A84);
    target_0200cd04(((void *)arg0) + 0x69E8);
    target_0203a420(((void *)arg0) + 0x6834);
    target_020b6020(((void *)arg0) + 0x66C4, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x65EC);
    target_020b6020(((void *)arg0) + 0x602C, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5F54);
    target_020b6020(((void *)arg0) + 0x4F84, 0xB, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x4EAC);
    target_020b6020(((void *)arg0) + 0x4BCC, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x4AF4);
    target_020b6020(((void *)arg0) + 0x3E04, 9, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3D2C);
    target_020b6020(((void *)arg0) + 0x3A4C, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3974);
    target_020b6020(((void *)arg0) + 0x3524, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x344C);
    target_020b6020(((void *)arg0) + 0x316C, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3094);
    target_020b6020(((void *)arg0) + 0x2AD4, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x29FC);
    target_020b6020(((void *)arg0) + 0x2714, 2, 0x174, target_020129c0);
    target_02012a18(((void *)arg0) + 0x262C);
    target_02008c44(((void *)arg0) + 0x2618);
    target_02008c44(((void *)arg0) + 0x2604);
    target_020b6020(((void *)arg0) + 0x25DC, 2, 0x14, target_02008c44);
    target_02008c44(((void *)arg0) + 0x25C8);
    target_020b6020(((void *)arg0) + 0x2528, 4, 0x28, target_01ff81fc);
    target_01ff81fc(((void *)arg0) + 0x2500);
    target_01ff81fc(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021e2dc4);
    target_02002878(arg0);
    return arg0;
}

