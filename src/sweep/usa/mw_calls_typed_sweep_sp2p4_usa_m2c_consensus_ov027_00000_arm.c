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
extern M2C_UNK target_021e236c;
extern M2C_UNK target_021e24fc;
extern M2C_UNK target_021e255c;
extern M2C_UNK target_021e25cc;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021df880(void *);

void * ov027_021de7ac_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e24fc;
    M2C_FIELD(arg0, M2C_UNK **, 0xD1DC) = &target_021e25cc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e255c;
    target_021df880(arg0);
    target_02005b70(((void *)arg0) + 0xD154);
    target_02005b70(((void *)arg0) + 0xD14C);
    target_020b6020(((void *)arg0) + 0xD12C, 4, 8, target_02005b70);
    target_02005b70(((void *)arg0) + 0xD110);
    target_0200cd04(((void *)arg0) + 0xD074);
    target_020b6020(((void *)arg0) + 0xC640, 7, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xC568);
    target_020b6020(((void *)arg0) + 0xA8A8, 0x14, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xA7D0);
    target_020b6020(((void *)arg0) + 0xA4F0, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xA418);
    target_020b6020(((void *)arg0) + 0x8D18, 0x10, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x8C40);
    target_020b6020(((void *)arg0) + 0x8510, 5, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x8438);
    target_020b6020(((void *)arg0) + 0x7D08, 5, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x7C30);
    target_020b6020(((void *)arg0) + 0x59B0, 0x18, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x58D8);
    target_020b6020(((void *)arg0) + 0x27F8, 0x22, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2720);
    target_020b6020(((void *)arg0) + 0x25B0, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021e236c);
    return arg0;
}

void * ov027_021de98c_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e24fc;
    M2C_FIELD(arg0, M2C_UNK **, 0xD1DC) = &target_021e25cc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e255c;
    target_021df880(arg0);
    target_02005b70(((void *)arg0) + 0xD154);
    target_02005b70(((void *)arg0) + 0xD14C);
    target_020b6020(((void *)arg0) + 0xD12C, 4, 8, target_02005b70);
    target_02005b70(((void *)arg0) + 0xD110);
    target_0200cd04(((void *)arg0) + 0xD074);
    target_020b6020(((void *)arg0) + 0xC640, 7, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xC568);
    target_020b6020(((void *)arg0) + 0xA8A8, 0x14, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xA7D0);
    target_020b6020(((void *)arg0) + 0xA4F0, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0xA418);
    target_020b6020(((void *)arg0) + 0x8D18, 0x10, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x8C40);
    target_020b6020(((void *)arg0) + 0x8510, 5, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x8438);
    target_020b6020(((void *)arg0) + 0x7D08, 5, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x7C30);
    target_020b6020(((void *)arg0) + 0x59B0, 0x18, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x58D8);
    target_020b6020(((void *)arg0) + 0x27F8, 0x22, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2720);
    target_020b6020(((void *)arg0) + 0x25B0, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_021e236c);
    target_02002878(arg0);
    return arg0;
}

