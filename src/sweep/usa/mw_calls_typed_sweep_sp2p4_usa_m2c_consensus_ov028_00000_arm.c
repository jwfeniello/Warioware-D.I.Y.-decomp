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
M2C_UNK ** target_0200794c(M2C_UNK **);
M2C_UNK ** target_02012838(M2C_UNK **);
M2C_UNK ** target_02012908(M2C_UNK **);
extern M2C_UNK target_021dfaac;
extern M2C_UNK target_021dfcb4;
extern M2C_UNK target_021dfd14;
extern M2C_UNK target_021dfd84;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
void * target_01ff81fc(void *);
void * target_02008c44(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021df180(void *);

void * ov028_021de67c_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfcb4;
    M2C_FIELD(arg0, M2C_UNK **, 0x326C) = &target_021dfd84;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021dfd14;
    target_021df180(arg0);
    target_02005b70(((void *)arg0) + 0x3264);
    target_02005b70(((void *)arg0) + 0x3218);
    target_0200cd04(((void *)arg0) + 0x317C);
    target_02012838(((void *)arg0) + 0x307C);
    target_02012838(((void *)arg0) + 0x2FA0);
    target_02012908(((void *)arg0) + 0x2EC8);
    target_02012898(((void *)arg0) + 0x2D58);
    target_02012898(((void *)arg0) + 0x2BE8);
    target_02005b70(((void *)arg0) + 0x2BE0);
    target_0200cd04(((void *)arg0) + 0x2B44);
    target_020b6020(((void *)arg0) + 0x2840, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2768);
    target_020b6020(((void *)arg0) + 0x25F8, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2520);
    target_0200794c(((void *)arg0) + 0x2514);
    target_02008c44(((void *)arg0) + 0x2500);
    target_01ff81fc(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021dfaac);
    return arg0;
}

void * ov028_021de7a8_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfcb4;
    M2C_FIELD(arg0, M2C_UNK **, 0x326C) = &target_021dfd84;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021dfd14;
    target_021df180(arg0);
    target_02005b70(((void *)arg0) + 0x3264);
    target_02005b70(((void *)arg0) + 0x3218);
    target_0200cd04(((void *)arg0) + 0x317C);
    target_02012838(((void *)arg0) + 0x307C);
    target_02012838(((void *)arg0) + 0x2FA0);
    target_02012908(((void *)arg0) + 0x2EC8);
    target_02012898(((void *)arg0) + 0x2D58);
    target_02012898(((void *)arg0) + 0x2BE8);
    target_02005b70(((void *)arg0) + 0x2BE0);
    target_0200cd04(((void *)arg0) + 0x2B44);
    target_020b6020(((void *)arg0) + 0x2840, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2768);
    target_020b6020(((void *)arg0) + 0x25F8, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2520);
    target_0200794c(((void *)arg0) + 0x2514);
    target_02008c44(((void *)arg0) + 0x2500);
    target_01ff81fc(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021dfaac);
    target_02002878(arg0);
    return arg0;
}

