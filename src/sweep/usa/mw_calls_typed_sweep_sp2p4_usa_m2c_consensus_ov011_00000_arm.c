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
M2C_UNK ** target_02012838(M2C_UNK **);
M2C_UNK ** target_02012908(M2C_UNK **);
extern M2C_UNK target_021e5bd4;
extern M2C_UNK target_021e5e98;
extern M2C_UNK target_021e5ef8;
extern M2C_UNK target_021e5f68;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
void * target_02008c44(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021e0324(void *);

void * ov011_021de864_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5e98;
    M2C_FIELD(arg0, M2C_UNK **, 0x150D0) = &target_021e5f68;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e5ef8;
    target_021e0324(arg0);
    target_02005b70(((void *)arg0) + 0x150C8);
    target_02005b70(((void *)arg0) + 0x150C0);
    target_02012838(((void *)arg0) + 0x1486C);
    target_02012838(((void *)arg0) + 0x14790);
    target_02005b70(((void *)arg0) + 0x14774);
    target_0200cd04(((void *)arg0) + 0x146D8);
    target_020b6020(((void *)arg0) + 0x14264, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1418C);
    target_020b6020(((void *)arg0) + 0x1360C, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x13534);
    target_020b6020(((void *)arg0) + 0x12564, 0xB, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1248C);
    target_020b6020(((void *)arg0) + 0x1203C, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x11F64);
    target_020b6020(((void *)arg0) + 0xDA64, 0x30, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xD98C);
    target_020b6020(((void *)arg0) + 0xB70C, 0x18, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xB634);
    target_020b6020(((void *)arg0) + 0x4334, 0x50, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x425C);
    target_020b6020(((void *)arg0) + 0x287C, 0x12, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x27A4);
    target_020b6020(((void *)arg0) + 0x2634, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x255C);
    target_020b6020(((void *)arg0) + 0x2520, 3, 0x14, target_02008c44);
    target_020b6020(((void *)arg0) + 0x24E4, 3, 0x14, target_02008c44);
    target_0203553c(arg0, &target_021e5bd4);
    return arg0;
}

void * ov011_021dea74_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5e98;
    M2C_FIELD(arg0, M2C_UNK **, 0x150D0) = &target_021e5f68;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e5ef8;
    target_021e0324(arg0);
    target_02005b70(((void *)arg0) + 0x150C8);
    target_02005b70(((void *)arg0) + 0x150C0);
    target_02012838(((void *)arg0) + 0x1486C);
    target_02012838(((void *)arg0) + 0x14790);
    target_02005b70(((void *)arg0) + 0x14774);
    target_0200cd04(((void *)arg0) + 0x146D8);
    target_020b6020(((void *)arg0) + 0x14264, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1418C);
    target_020b6020(((void *)arg0) + 0x1360C, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x13534);
    target_020b6020(((void *)arg0) + 0x12564, 0xB, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x1248C);
    target_020b6020(((void *)arg0) + 0x1203C, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x11F64);
    target_020b6020(((void *)arg0) + 0xDA64, 0x30, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xD98C);
    target_020b6020(((void *)arg0) + 0xB70C, 0x18, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xB634);
    target_020b6020(((void *)arg0) + 0x4334, 0x50, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x425C);
    target_020b6020(((void *)arg0) + 0x287C, 0x12, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x27A4);
    target_020b6020(((void *)arg0) + 0x2634, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x255C);
    target_020b6020(((void *)arg0) + 0x2520, 3, 0x14, target_02008c44);
    target_020b6020(((void *)arg0) + 0x24E4, 3, 0x14, target_02008c44);
    target_0203553c(arg0, &target_021e5bd4);
    target_02002878(arg0);
    return arg0;
}

