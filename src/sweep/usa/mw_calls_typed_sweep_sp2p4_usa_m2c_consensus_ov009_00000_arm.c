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
extern M2C_UNK target_021e1cec;
extern M2C_UNK target_021e1e80;
extern M2C_UNK target_021e1ee0;
extern M2C_UNK target_021e1f50;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
void * target_01ff81fc(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021df5ac(void *);

void * ov009_021de704_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1e80;
    M2C_FIELD(arg0, M2C_UNK **, 0x112B8) = &target_021e1f50;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e1ee0;
    target_021df5ac(arg0);
    target_02005b70(((void *)arg0) + 0x11228);
    target_0200cd04(((void *)arg0) + 0x1118C);
    target_020b6020(((void *)arg0) + 0x10E88, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x10DB0);
    target_020b6020(((void *)arg0) + 0xE6E0, 0x1B, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xE608);
    target_020b6020(((void *)arg0) + 0xD4C8, 0xC, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xD3F0);
    target_020b6020(((void *)arg0) + 0xCFA0, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xCEC8);
    target_020b6020(((void *)arg0) + 0x3F08, 0x64, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3E30);
    target_020b6020(((void *)arg0) + 0x3CC0, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3BE8);
    target_020b6020(((void *)arg0) + 0x2568, 0x80, 0x28, target_01ff81fc);
    target_0203553c(arg0, &target_021e1cec);
    return arg0;
}

void * ov009_021de85c_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1e80;
    M2C_FIELD(arg0, M2C_UNK **, 0x112B8) = &target_021e1f50;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e1ee0;
    target_021df5ac(arg0);
    target_02005b70(((void *)arg0) + 0x11228);
    target_0200cd04(((void *)arg0) + 0x1118C);
    target_020b6020(((void *)arg0) + 0x10E88, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x10DB0);
    target_020b6020(((void *)arg0) + 0xE6E0, 0x1B, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xE608);
    target_020b6020(((void *)arg0) + 0xD4C8, 0xC, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xD3F0);
    target_020b6020(((void *)arg0) + 0xCFA0, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xCEC8);
    target_020b6020(((void *)arg0) + 0x3F08, 0x64, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3E30);
    target_020b6020(((void *)arg0) + 0x3CC0, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x3BE8);
    target_020b6020(((void *)arg0) + 0x2568, 0x80, 0x28, target_01ff81fc);
    target_0203553c(arg0, &target_021e1cec);
    target_02002878(arg0);
    return arg0;
}

