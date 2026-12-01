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
extern M2C_UNK target_021e358c;
extern M2C_UNK target_021e3878;
extern M2C_UNK target_021e38d8;
extern M2C_UNK target_021e3948;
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
void target_021dffd4(void *);

void * ov013_021de808_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3878;
    M2C_FIELD(arg0, M2C_UNK **, 0x1864C) = &target_021e3948;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e38d8;
    target_021dffd4(arg0);
    target_0203aa6c(((void *)arg0) + 0xCFD8);
    target_02046c20(((void *)arg0) + 0xCCCC);
    target_02045da8(((void *)arg0) + 0xC8DC);
    target_02012898(((void *)arg0) + 0xC76C);
    target_02005b70(((void *)arg0) + 0xC750);
    target_0200cd04(((void *)arg0) + 0xC6B4);
    target_0203a420(((void *)arg0) + 0xC500);
    target_020b6020(((void *)arg0) + 0x7A40, 0x34, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x7968);
    target_020b6020(((void *)arg0) + 0x70C8, 6, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6FF0);
    target_020b6020(((void *)arg0) + 0x6470, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6398);
    target_020b6020(((void *)arg0) + 0x6228, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6150);
    target_020b6020(((void *)arg0) + 0x5E70, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5D98);
    target_020b6020(((void *)arg0) + 0x5C28, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5B50);
    target_020b6020(((void *)arg0) + 0x5870, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5798);
    target_020b6020(((void *)arg0) + 0x30C8, 0x1B, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2FF0);
    target_020b6020(((void *)arg0) + 0x2A30, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2958);
    target_020b6020(((void *)arg0) + 0x2670, 2, 0x174, target_020129c0);
    target_02012a18(((void *)arg0) + 0x2588);
    target_02005b70(((void *)arg0) + 0x2580);
    target_02005b70(((void *)arg0) + 0x2578);
    target_02005b70(((void *)arg0) + 0x2570);
    target_020b6020(((void *)arg0) + 0x2550, 4, 8, target_02005b70);
    target_020b6020(((void *)arg0) + 0x2528, 2, 0x14, target_02008c44);
    target_02008c44(((void *)arg0) + 0x2514);
    target_02008c44(((void *)arg0) + 0x2500);
    target_01ff81fc(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021e358c);
    return arg0;
}

void * ov013_021dea8c_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3878;
    M2C_FIELD(arg0, M2C_UNK **, 0x1864C) = &target_021e3948;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e38d8;
    target_021dffd4(arg0);
    target_0203aa6c(((void *)arg0) + 0xCFD8);
    target_02046c20(((void *)arg0) + 0xCCCC);
    target_02045da8(((void *)arg0) + 0xC8DC);
    target_02012898(((void *)arg0) + 0xC76C);
    target_02005b70(((void *)arg0) + 0xC750);
    target_0200cd04(((void *)arg0) + 0xC6B4);
    target_0203a420(((void *)arg0) + 0xC500);
    target_020b6020(((void *)arg0) + 0x7A40, 0x34, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x7968);
    target_020b6020(((void *)arg0) + 0x70C8, 6, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6FF0);
    target_020b6020(((void *)arg0) + 0x6470, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6398);
    target_020b6020(((void *)arg0) + 0x6228, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6150);
    target_020b6020(((void *)arg0) + 0x5E70, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5D98);
    target_020b6020(((void *)arg0) + 0x5C28, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5B50);
    target_020b6020(((void *)arg0) + 0x5870, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5798);
    target_020b6020(((void *)arg0) + 0x30C8, 0x1B, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2FF0);
    target_020b6020(((void *)arg0) + 0x2A30, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2958);
    target_020b6020(((void *)arg0) + 0x2670, 2, 0x174, target_020129c0);
    target_02012a18(((void *)arg0) + 0x2588);
    target_02005b70(((void *)arg0) + 0x2580);
    target_02005b70(((void *)arg0) + 0x2578);
    target_02005b70(((void *)arg0) + 0x2570);
    target_020b6020(((void *)arg0) + 0x2550, 4, 8, target_02005b70);
    target_020b6020(((void *)arg0) + 0x2528, 2, 0x14, target_02008c44);
    target_02008c44(((void *)arg0) + 0x2514);
    target_02008c44(((void *)arg0) + 0x2500);
    target_01ff81fc(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021e358c);
    target_02002878(arg0);
    return arg0;
}

