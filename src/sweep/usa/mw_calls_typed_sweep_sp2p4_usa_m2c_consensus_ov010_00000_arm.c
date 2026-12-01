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
extern M2C_UNK target_021e1d14;
extern M2C_UNK target_021e1fa4;
extern M2C_UNK target_021e2004;
extern M2C_UNK target_021e2074;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
void * target_02008c44(void *);
void * target_0200feb4(void *);
void * target_02011758(void *);
void * target_02011f90(void *);
void * target_02035084(void *, void *);
void * target_0203553c(void *, void *);
void target_0200138c(void *);
void target_02002878(void *);
void target_02008c18(void *);
void target_020b5f70(void *, s32, s32, void *, void *);
void target_020b6020(void *, s32, s32, void *);
void target_021df424(void *);

void * ov010_021de4e0_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    target_0200138c(((void *)arg0) + 0x27494);
    target_02035084(arg0, &target_021e1d14);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1fa4;
    M2C_FIELD(arg0, M2C_UNK **, 0x27494) = &target_021e2074;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e2004;
    target_02008c18(((void *)arg0) + 0x24D8);
    target_0200feb4(((void *)arg0) + 0x24EC);
    target_020b5f70(((void *)arg0) + 0x25C4, 2, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x28A4);
    target_020b5f70(((void *)arg0) + 0x297C, 0x21, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x58EC);
    target_020b5f70(((void *)arg0) + 0x59C4, 8, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x6544);
    target_020b5f70(((void *)arg0) + 0x661C, 0x169, 0x170, target_02011758, target_02012898);
    target_0200feb4(((void *)arg0) + 0x26D0C);
    target_020b5f70(((void *)arg0) + 0x26DE4, 3, 0x170, target_02011758, target_02012898);
    target_02011f90(((void *)arg0) + 0x27234);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    return arg0;
}

void * ov010_021de654_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1fa4;
    M2C_FIELD(arg0, M2C_UNK **, 0x27494) = &target_021e2074;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e2004;
    target_021df424(arg0);
    target_02005b70(((void *)arg0) + 0x272F4);
    target_0200cd04(((void *)arg0) + 0x27258);
    target_020b6020(((void *)arg0) + 0x26DE4, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x26D0C);
    target_020b6020(((void *)arg0) + 0x661C, 0x169, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6544);
    target_020b6020(((void *)arg0) + 0x59C4, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x58EC);
    target_020b6020(((void *)arg0) + 0x297C, 0x21, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x28A4);
    target_020b6020(((void *)arg0) + 0x25C4, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x24EC);
    target_02008c44(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021e1d14);
    return arg0;
}

void * ov010_021de780_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e1fa4;
    M2C_FIELD(arg0, M2C_UNK **, 0x27494) = &target_021e2074;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e2004;
    target_021df424(arg0);
    target_02005b70(((void *)arg0) + 0x272F4);
    target_0200cd04(((void *)arg0) + 0x27258);
    target_020b6020(((void *)arg0) + 0x26DE4, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x26D0C);
    target_020b6020(((void *)arg0) + 0x661C, 0x169, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6544);
    target_020b6020(((void *)arg0) + 0x59C4, 8, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x58EC);
    target_020b6020(((void *)arg0) + 0x297C, 0x21, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x28A4);
    target_020b6020(((void *)arg0) + 0x25C4, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x24EC);
    target_02008c44(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021e1d14);
    target_02002878(arg0);
    return arg0;
}

