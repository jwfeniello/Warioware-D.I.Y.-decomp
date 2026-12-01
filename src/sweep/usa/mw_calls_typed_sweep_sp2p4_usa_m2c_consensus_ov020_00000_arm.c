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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021e78cc;
extern M2C_UNK target_021e7c5c;
extern M2C_UNK target_021e7cbc;
extern M2C_UNK target_021e7dbc;
s32 target_01ff9ca0(void **);
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
s32 target_0203d6e4(void *);
void * target_01ff81fc(void *);
void * target_02008c44(void *);
void * target_02033344(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_02005e68(void *);
void target_020b6020(void *, s32, s32, void *);
void target_021e08a8(void *);

void * ov020_021de8c8_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e7c5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x422EC) = &target_021e7dbc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e7cbc;
    target_021e08a8(arg0);
    target_02005e68(&target_020ca010);
    target_02005b70(((void *)arg0) + 0x411D0);
    target_02005b70(((void *)arg0) + 0x411C8);
    target_02005b70(((void *)arg0) + 0x411C0);
    target_02033344(((void *)arg0) + 0x3F824);
    target_01ff9ca0(((void *)arg0) + 0xD640);
    target_02005b70(((void *)arg0) + 0xD624);
    target_0200cd04(((void *)arg0) + 0xD588);
    target_02012898(((void *)arg0) + 0xD3F4);
    target_02012838(((void *)arg0) + 0xD318);
    target_02012838(((void *)arg0) + 0xD23C);
    target_02012838(((void *)arg0) + 0xD160);
    target_02012838(((void *)arg0) + 0xD084);
    target_02012838(((void *)arg0) + 0xCFA8);
    target_02012838(((void *)arg0) + 0xCECC);
    target_02012838(((void *)arg0) + 0xCDF0);
    target_02012838(((void *)arg0) + 0xCD14);
    target_02012838(((void *)arg0) + 0xCC38);
    target_02012838(((void *)arg0) + 0xCB5C);
    target_02012838(((void *)arg0) + 0xCA80);
    target_02012838(((void *)arg0) + 0xC9A4);
    target_020b6020(((void *)arg0) + 0xBE04, 8, 0x174, target_0203d6e4);
    target_020b6020(((void *)arg0) + 0x7844, 0x30, 0x174, target_0203d6e4);
    target_02012898(((void *)arg0) + 0x76D4);
    target_02012898(((void *)arg0) + 0x7564);
    target_02012898(((void *)arg0) + 0x73F4);
    target_02012898(((void *)arg0) + 0x7284);
    target_02012898(((void *)arg0) + 0x7114);
    target_02012908(((void *)arg0) + 0x703C);
    target_020b6020(((void *)arg0) + 0x6D5C, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6C84);
    target_02012908(((void *)arg0) + 0x6BAC);
    target_020b6020(((void *)arg0) + 0x675C, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6684);
    target_020b6020(((void *)arg0) + 0x2D04, 0x28, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2C2C);
    target_02012898(((void *)arg0) + 0x2ABC);
    target_02012898(((void *)arg0) + 0x294C);
    target_02012898(((void *)arg0) + 0x27DC);
    target_02012908(((void *)arg0) + 0x2704);
    target_02012908(((void *)arg0) + 0x262C);
    target_02008c44(((void *)arg0) + 0x2618);
    target_02008c44(((void *)arg0) + 0x2604);
    target_02008c44(((void *)arg0) + 0x25F0);
    target_0200794c(((void *)arg0) + 0x25E4);
    target_0200794c(((void *)arg0) + 0x25D8);
    target_0200794c(((void *)arg0) + 0x25CC);
    target_0200794c(((void *)arg0) + 0x25C0);
    target_0200794c(((void *)arg0) + 0x25B4);
    target_0200794c(((void *)arg0) + 0x25A8);
    target_01ff81fc(((void *)arg0) + 0x2580);
    target_01ff81fc(((void *)arg0) + 0x2558);
    target_01ff81fc(((void *)arg0) + 0x2530);
    target_01ff81fc(((void *)arg0) + 0x2508);
    target_0203553c(arg0, &target_021e78cc);
    return arg0;
}

void * ov020_021debd8_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e7c5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x422EC) = &target_021e7dbc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e7cbc;
    target_021e08a8(arg0);
    target_02005e68(&target_020ca010);
    target_02005b70(((void *)arg0) + 0x411D0);
    target_02005b70(((void *)arg0) + 0x411C8);
    target_02005b70(((void *)arg0) + 0x411C0);
    target_02033344(((void *)arg0) + 0x3F824);
    target_01ff9ca0(((void *)arg0) + 0xD640);
    target_02005b70(((void *)arg0) + 0xD624);
    target_0200cd04(((void *)arg0) + 0xD588);
    target_02012898(((void *)arg0) + 0xD3F4);
    target_02012838(((void *)arg0) + 0xD318);
    target_02012838(((void *)arg0) + 0xD23C);
    target_02012838(((void *)arg0) + 0xD160);
    target_02012838(((void *)arg0) + 0xD084);
    target_02012838(((void *)arg0) + 0xCFA8);
    target_02012838(((void *)arg0) + 0xCECC);
    target_02012838(((void *)arg0) + 0xCDF0);
    target_02012838(((void *)arg0) + 0xCD14);
    target_02012838(((void *)arg0) + 0xCC38);
    target_02012838(((void *)arg0) + 0xCB5C);
    target_02012838(((void *)arg0) + 0xCA80);
    target_02012838(((void *)arg0) + 0xC9A4);
    target_020b6020(((void *)arg0) + 0xBE04, 8, 0x174, target_0203d6e4);
    target_020b6020(((void *)arg0) + 0x7844, 0x30, 0x174, target_0203d6e4);
    target_02012898(((void *)arg0) + 0x76D4);
    target_02012898(((void *)arg0) + 0x7564);
    target_02012898(((void *)arg0) + 0x73F4);
    target_02012898(((void *)arg0) + 0x7284);
    target_02012898(((void *)arg0) + 0x7114);
    target_02012908(((void *)arg0) + 0x703C);
    target_020b6020(((void *)arg0) + 0x6D5C, 2, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6C84);
    target_02012908(((void *)arg0) + 0x6BAC);
    target_020b6020(((void *)arg0) + 0x675C, 3, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x6684);
    target_020b6020(((void *)arg0) + 0x2D04, 0x28, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x2C2C);
    target_02012898(((void *)arg0) + 0x2ABC);
    target_02012898(((void *)arg0) + 0x294C);
    target_02012898(((void *)arg0) + 0x27DC);
    target_02012908(((void *)arg0) + 0x2704);
    target_02012908(((void *)arg0) + 0x262C);
    target_02008c44(((void *)arg0) + 0x2618);
    target_02008c44(((void *)arg0) + 0x2604);
    target_02008c44(((void *)arg0) + 0x25F0);
    target_0200794c(((void *)arg0) + 0x25E4);
    target_0200794c(((void *)arg0) + 0x25D8);
    target_0200794c(((void *)arg0) + 0x25CC);
    target_0200794c(((void *)arg0) + 0x25C0);
    target_0200794c(((void *)arg0) + 0x25B4);
    target_0200794c(((void *)arg0) + 0x25A8);
    target_01ff81fc(((void *)arg0) + 0x2580);
    target_01ff81fc(((void *)arg0) + 0x2558);
    target_01ff81fc(((void *)arg0) + 0x2530);
    target_01ff81fc(((void *)arg0) + 0x2508);
    target_0203553c(arg0, &target_021e78cc);
    target_02002878(arg0);
    return arg0;
}

