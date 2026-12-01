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
M2C_UNK ** target_0204094c(M2C_UNK **);
M2C_UNK ** target_02046c20(M2C_UNK **);
extern M2C_UNK target_021e55fc;
extern M2C_UNK target_021e5a5c;
extern M2C_UNK target_021e5abc;
extern M2C_UNK target_021e5b2c;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
s32 target_0203a420(void *);
void * target_01ff81fc(void *);
void * target_02008c44(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021e0340(void *);

void * ov016_021de828_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5a5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x17D40) = &target_021e5b2c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e5abc;
    target_021e0340(arg0);
    target_0203aa6c(((void *)arg0) + 0xC6F4);
    target_02046c20(((void *)arg0) + 0xC3B0);
    target_02005b70(((void *)arg0) + 0xC394);
    target_0200cd04(((void *)arg0) + 0xC2F8);
    target_0203a420(((void *)arg0) + 0xC144);
    target_020b6020(((void *)arg0) + 0x9794, 0x1D, 0x170, target_02012898);
    target_0204094c(((void *)arg0) + 0x94D8);
    target_020b6020(((void *)arg0) + 0x91F8, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x9120);
    target_02005b70(((void *)arg0) + 0x9118);
    target_0200cd04(((void *)arg0) + 0x907C);
    target_020b6020(((void *)arg0) + 0x8D78, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x8CA0);
    target_020b6020(((void *)arg0) + 0x8B30, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x8A58);
    target_020b6020(((void *)arg0) + 0x7358, 0x10, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x7280);
    target_020b6020(((void *)arg0) + 0x6590, 9, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x64B8);
    target_020b6020(((void *)arg0) + 0x5C18, 6, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5B40);
    target_020b6020(((void *)arg0) + 0x56F0, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5618);
    target_020b6020(((void *)arg0) + 0x51C8, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x50F0);
    target_020b6020(((void *)arg0) + 0x4400, 9, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x4328);
    target_020b6020(((void *)arg0) + 0x34C8, 0xA, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x33F0);
    target_020b6020(((void *)arg0) + 0x2700, 9, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2628);
    target_02008c44(((void *)arg0) + 0x2614);
    target_020b6020(((void *)arg0) + 0x2538, 0xB, 0x14, target_02008c44);
    target_01ff81fc(((void *)arg0) + 0x2510);
    target_01ff81fc(((void *)arg0) + 0x24E8);
    target_0203553c(arg0, &target_021e55fc);
    return arg0;
}

void * ov016_021deab4_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5a5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x17D40) = &target_021e5b2c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e5abc;
    target_021e0340(arg0);
    target_0203aa6c(((void *)arg0) + 0xC6F4);
    target_02046c20(((void *)arg0) + 0xC3B0);
    target_02005b70(((void *)arg0) + 0xC394);
    target_0200cd04(((void *)arg0) + 0xC2F8);
    target_0203a420(((void *)arg0) + 0xC144);
    target_020b6020(((void *)arg0) + 0x9794, 0x1D, 0x170, target_02012898);
    target_0204094c(((void *)arg0) + 0x94D8);
    target_020b6020(((void *)arg0) + 0x91F8, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x9120);
    target_02005b70(((void *)arg0) + 0x9118);
    target_0200cd04(((void *)arg0) + 0x907C);
    target_020b6020(((void *)arg0) + 0x8D78, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x8CA0);
    target_020b6020(((void *)arg0) + 0x8B30, 1, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x8A58);
    target_020b6020(((void *)arg0) + 0x7358, 0x10, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x7280);
    target_020b6020(((void *)arg0) + 0x6590, 9, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x64B8);
    target_020b6020(((void *)arg0) + 0x5C18, 6, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5B40);
    target_020b6020(((void *)arg0) + 0x56F0, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x5618);
    target_020b6020(((void *)arg0) + 0x51C8, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x50F0);
    target_020b6020(((void *)arg0) + 0x4400, 9, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x4328);
    target_020b6020(((void *)arg0) + 0x34C8, 0xA, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x33F0);
    target_020b6020(((void *)arg0) + 0x2700, 9, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2628);
    target_02008c44(((void *)arg0) + 0x2614);
    target_020b6020(((void *)arg0) + 0x2538, 0xB, 0x14, target_02008c44);
    target_01ff81fc(((void *)arg0) + 0x2510);
    target_01ff81fc(((void *)arg0) + 0x24E8);
    target_0203553c(arg0, &target_021e55fc);
    target_02002878(arg0);
    return arg0;
}

