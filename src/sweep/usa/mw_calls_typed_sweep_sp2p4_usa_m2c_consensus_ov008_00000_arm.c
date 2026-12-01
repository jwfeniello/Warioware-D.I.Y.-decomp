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
extern M2C_UNK target_021e5710;
extern M2C_UNK target_021e5978;
extern M2C_UNK target_021e59d8;
extern M2C_UNK target_021e5a48;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
s32 target_0203a420(void *);
void * target_01ff81fc(void *);
void * target_02008c44(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021dfc30(void *);

void * ov008_021de7b8_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5978;
    M2C_FIELD(arg0, M2C_UNK **, 0x3B19C) = &target_021e5a48;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e59d8;
    target_021dfc30(arg0);
    target_0203aa6c(((void *)arg0) + 0x2FB50);
    target_02005b70(((void *)arg0) + 0x2FB04);
    target_0200cd04(((void *)arg0) + 0x2FA68);
    target_0203a420(((void *)arg0) + 0x2F8B4);
    target_02012908(((void *)arg0) + 0x2F7DC);
    target_020b6020(((void *)arg0) + 0x2EC5C, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2EB84);
    target_020b6020(((void *)arg0) + 0x2A684, 0x30, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2A5AC);
    target_020b6020(((void *)arg0) + 0x274CC, 0x22, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x273F4);
    target_020b6020(((void *)arg0) + 0x25A14, 0x12, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2593C);
    target_020b6020(((void *)arg0) + 0x2537C, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x252A4);
    target_020b6020(((void *)arg0) + 0x24B74, 5, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x24A9C);
    target_020b6020(((void *)arg0) + 0x237EC, 0xD, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x23714);
    target_020b6020(((void *)arg0) + 0x22744, 0xB, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2266C);
    target_02005b70(((void *)arg0) + 0x22664);
    target_02005b70(((void *)arg0) + 0x2265C);
    target_02005b70(((void *)arg0) + 0x22654);
    target_02008c44(((void *)arg0) + 0x22640);
    target_02008c44(((void *)arg0) + 0x2262C);
    target_02008c44(((void *)arg0) + 0x22618);
    target_02008c44(((void *)arg0) + 0x22604);
    target_02008c44(((void *)arg0) + 0x225F0);
    target_020b6020(((void *)arg0) + 0x22550, 4, 0x28, target_01ff81fc);
    target_01ff81fc(((void *)arg0) + 0x22528);
    target_020b6020(((void *)arg0) + 0x224D8, 2, 0x28, target_01ff81fc);
    target_0203553c(arg0, &target_021e5710);
    return arg0;
}

void * ov008_021dea04_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5978;
    M2C_FIELD(arg0, M2C_UNK **, 0x3B19C) = &target_021e5a48;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e59d8;
    target_021dfc30(arg0);
    target_0203aa6c(((void *)arg0) + 0x2FB50);
    target_02005b70(((void *)arg0) + 0x2FB04);
    target_0200cd04(((void *)arg0) + 0x2FA68);
    target_0203a420(((void *)arg0) + 0x2F8B4);
    target_02012908(((void *)arg0) + 0x2F7DC);
    target_020b6020(((void *)arg0) + 0x2EC5C, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2EB84);
    target_020b6020(((void *)arg0) + 0x2A684, 0x30, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2A5AC);
    target_020b6020(((void *)arg0) + 0x274CC, 0x22, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x273F4);
    target_020b6020(((void *)arg0) + 0x25A14, 0x12, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2593C);
    target_020b6020(((void *)arg0) + 0x2537C, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x252A4);
    target_020b6020(((void *)arg0) + 0x24B74, 5, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x24A9C);
    target_020b6020(((void *)arg0) + 0x237EC, 0xD, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x23714);
    target_020b6020(((void *)arg0) + 0x22744, 0xB, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2266C);
    target_02005b70(((void *)arg0) + 0x22664);
    target_02005b70(((void *)arg0) + 0x2265C);
    target_02005b70(((void *)arg0) + 0x22654);
    target_02008c44(((void *)arg0) + 0x22640);
    target_02008c44(((void *)arg0) + 0x2262C);
    target_02008c44(((void *)arg0) + 0x22618);
    target_02008c44(((void *)arg0) + 0x22604);
    target_02008c44(((void *)arg0) + 0x225F0);
    target_020b6020(((void *)arg0) + 0x22550, 4, 0x28, target_01ff81fc);
    target_01ff81fc(((void *)arg0) + 0x22528);
    target_020b6020(((void *)arg0) + 0x224D8, 2, 0x28, target_01ff81fc);
    target_0203553c(arg0, &target_021e5710);
    target_02002878(arg0);
    return arg0;
}

