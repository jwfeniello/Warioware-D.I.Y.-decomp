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
M2C_UNK ** target_02046c20(M2C_UNK **);
extern M2C_UNK target_021e0690;
extern M2C_UNK target_021e0aa8;
extern M2C_UNK target_021e0b08;
extern M2C_UNK target_021e0b78;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
void * target_01ff81fc(void *);
void * target_02008c44(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021df56c(void *);

void * ov001_021de6d8_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e0aa8;
    M2C_FIELD(arg0, M2C_UNK **, 0x44A4) = &target_021e0b78;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e0b08;
    target_021df56c(arg0);
    target_02046c20(((void *)arg0) + 0x4178);
    target_02005b70(((void *)arg0) + 0x415C);
    target_0200cd04(((void *)arg0) + 0x40C0);
    target_020b6020(((void *)arg0) + 0x3F2C, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3E54);
    target_020b6020(((void *)arg0) + 0x3B74, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3A9C);
    target_020b6020(((void *)arg0) + 0x37BC, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x36E4);
    target_020b6020(((void *)arg0) + 0x2714, 0xB, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x263C);
    target_02005b70(((void *)arg0) + 0x2634);
    target_02005b70(((void *)arg0) + 0x262C);
    target_02008c44(((void *)arg0) + 0x2618);
    target_02008c44(((void *)arg0) + 0x2604);
    target_020b6020(((void *)arg0) + 0x25A0, 5, 0x14, target_02008c44);
    target_020b6020(((void *)arg0) + 0x24D8, 5, 0x28, target_01ff81fc);
    target_0203553c(arg0, &target_021e0690);
    return arg0;
}

void * ov001_021de844_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e0aa8;
    M2C_FIELD(arg0, M2C_UNK **, 0x44A4) = &target_021e0b78;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e0b08;
    target_021df56c(arg0);
    target_02046c20(((void *)arg0) + 0x4178);
    target_02005b70(((void *)arg0) + 0x415C);
    target_0200cd04(((void *)arg0) + 0x40C0);
    target_020b6020(((void *)arg0) + 0x3F2C, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3E54);
    target_020b6020(((void *)arg0) + 0x3B74, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3A9C);
    target_020b6020(((void *)arg0) + 0x37BC, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x36E4);
    target_020b6020(((void *)arg0) + 0x2714, 0xB, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x263C);
    target_02005b70(((void *)arg0) + 0x2634);
    target_02005b70(((void *)arg0) + 0x262C);
    target_02008c44(((void *)arg0) + 0x2618);
    target_02008c44(((void *)arg0) + 0x2604);
    target_020b6020(((void *)arg0) + 0x25A0, 5, 0x14, target_02008c44);
    target_020b6020(((void *)arg0) + 0x24D8, 5, 0x28, target_01ff81fc);
    target_0203553c(arg0, &target_021e0690);
    target_02002878(arg0);
    return arg0;
}

