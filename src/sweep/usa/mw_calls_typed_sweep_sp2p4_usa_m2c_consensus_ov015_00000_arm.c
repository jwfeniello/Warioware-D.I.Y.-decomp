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
M2C_UNK ** target_02046c20(M2C_UNK **);
extern M2C_UNK target_021e316c;
extern M2C_UNK target_021e3398;
extern M2C_UNK target_021e33f8;
extern M2C_UNK target_021e3468;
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
void target_021dfa90(void *);

void * ov015_021de788_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3398;
    M2C_FIELD(arg0, M2C_UNK **, 0x21AA8) = &target_021e3468;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e33f8;
    target_021dfa90(arg0);
    target_0203aa6c(((void *)arg0) + 0x16454);
    target_02046c20(((void *)arg0) + 0x16148);
    target_02005b70(((void *)arg0) + 0x1612C);
    target_0200cd04(((void *)arg0) + 0x16090);
    target_0203a420(((void *)arg0) + 0x15EDC);
    target_020b6020(((void *)arg0) + 0x15BFC, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x15B24);
    target_020b6020(((void *)arg0) + 0x15844, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1576C);
    target_020b6020(((void *)arg0) + 0x13EFC, 0x11, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x13E24);
    target_020b6020(((void *)arg0) + 0x13B44, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x13A6C);
    target_020b6020(((void *)arg0) + 0x1378C, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x136B4);
    target_020b6020(((void *)arg0) + 0x130F4, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1301C);
    target_020b6020(((void *)arg0) + 0x12A5C, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x12984);
    target_020b6020(((void *)arg0) + 0x1269C, 2, 0x174, target_020129c0);
    target_02012a18(((void *)arg0) + 0x125B4);
    target_02005b70(((void *)arg0) + 0x125AC);
    target_02008c44(((void *)arg0) + 0x12598);
    target_020b6020(((void *)arg0) + 0x12570, 2, 0x14, target_02008c44);
    target_02008c44(((void *)arg0) + 0x1255C);
    target_02008c44(((void *)arg0) + 0x12548);
    target_02008c44(((void *)arg0) + 0x12534);
    target_01ff81fc(((void *)arg0) + 0x12500);
    target_01ff81fc(((void *)arg0) + 0x124D8);
    target_0203553c(arg0, &target_021e316c);
    return arg0;
}

void * ov015_021de9a8_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3398;
    M2C_FIELD(arg0, M2C_UNK **, 0x21AA8) = &target_021e3468;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e33f8;
    target_021dfa90(arg0);
    target_0203aa6c(((void *)arg0) + 0x16454);
    target_02046c20(((void *)arg0) + 0x16148);
    target_02005b70(((void *)arg0) + 0x1612C);
    target_0200cd04(((void *)arg0) + 0x16090);
    target_0203a420(((void *)arg0) + 0x15EDC);
    target_020b6020(((void *)arg0) + 0x15BFC, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x15B24);
    target_020b6020(((void *)arg0) + 0x15844, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1576C);
    target_020b6020(((void *)arg0) + 0x13EFC, 0x11, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x13E24);
    target_020b6020(((void *)arg0) + 0x13B44, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x13A6C);
    target_020b6020(((void *)arg0) + 0x1378C, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x136B4);
    target_020b6020(((void *)arg0) + 0x130F4, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1301C);
    target_020b6020(((void *)arg0) + 0x12A5C, 4, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x12984);
    target_020b6020(((void *)arg0) + 0x1269C, 2, 0x174, target_020129c0);
    target_02012a18(((void *)arg0) + 0x125B4);
    target_02005b70(((void *)arg0) + 0x125AC);
    target_02008c44(((void *)arg0) + 0x12598);
    target_020b6020(((void *)arg0) + 0x12570, 2, 0x14, target_02008c44);
    target_02008c44(((void *)arg0) + 0x1255C);
    target_02008c44(((void *)arg0) + 0x12548);
    target_02008c44(((void *)arg0) + 0x12534);
    target_01ff81fc(((void *)arg0) + 0x12500);
    target_01ff81fc(((void *)arg0) + 0x124D8);
    target_0203553c(arg0, &target_021e316c);
    target_02002878(arg0);
    return arg0;
}

