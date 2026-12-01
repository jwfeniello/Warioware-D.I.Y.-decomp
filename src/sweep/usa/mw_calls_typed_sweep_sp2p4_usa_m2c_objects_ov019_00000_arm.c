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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK target_02005ba4();
M2C_UNK target_0200ee2c();
M2C_UNK target_02037bd4();
M2C_UNK target_022030bc();
M2C_UNK target_02204278();
M2C_UNK target_022043bc();
M2C_UNK target_02204418();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
s32 target_020313b4();

void ov019_021e3578_usa_m2c_objects_sweep_sp2p4_args(void *arg0, void *arg1) {
    s32 temp_r0;
    s32 var_r1;

    target_02037bd4(arg0, arg1, 0, 1, 0);
    M2C_FIELD(arg0, s32 *, 0x2B768) = -1;
    M2C_FIELD(arg0, s32 *, 0x2B814) = -1;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r0) {
    case 0x1:
        target_02204418(arg0);
        target_022030bc(arg0, arg0 + 0x147E0, 0);
        break;
    case 0x40:
        target_022043bc(arg0);
        target_022030bc(arg0, arg0 + 0x147E0, 1);
        break;
    }
    target_0200ee2c(arg0 + 0x3088, 1);
    if (target_020313b4(M2C_FIELD(&target_021cad24, void **, 0xB2C)) >= 2) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_0200ee2c(arg0 + 0x31F8, var_r1);
    target_0200ee2c(arg0 + 0x2F18, 0);
    target_0200ee2c(arg0 + 0x3648, 0);
    target_0200ee2c(arg0 + 0x3368, 0);
    target_0200ee2c(arg0 + 0x34D8, 0);
    target_0200ee2c(arg0 + 0x4618, 0);
    target_0200ee2c(arg0 + 0x4788, 0);
    target_0200ee2c(arg0 + 0x48F8, 0);
    target_0200ee2c(arg0 + 0x4A68, 0);
    target_0200ee2c(arg0 + 0x4BD8, 1);
    target_0200ee2c(arg0 + 0x4D48, 1);
    target_0200ee2c(arg0 + 0x4EB8, 1);
    target_0200ee2c(arg0 + 0x55E8, 1);
    target_02204278(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    target_02005ba4(arg0 + 0x29D8, 6);
}

