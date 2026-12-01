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
M2C_UNK target_0202c25c();
M2C_UNK target_021fbcd8();
M2C_UNK target_021fbd50();
M2C_UNK target_0220185c();
M2C_UNK target_02202800();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_022059b8;
extern M2C_UNK target_022059c0;
extern M2C_UNK target_02205a00;
extern M2C_UNK target_02205a18;
extern M2C_UNK target_02205a20;
extern M2C_UNK target_02205ad0;

void ov005_021eb640_usa_m2c_objects_sweep_sp2p4_args(void *arg0) {
    if (M2C_FIELD(&target_021a4d24, u8 *, 0xC9B) == 0) {
        M2C_FIELD(&target_021a4d24, u8 *, 0xC9B) = 1U;
        M2C_FIELD(&target_021cad24, s8 *, 0xB08) = 1;
        target_0202c25c(&target_021a2d24);
    }
    target_021fbcd8(arg0, M2C_FIELD(&target_02205ad0, const Copy2 *, 0x0), 1);
    target_02202800(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ov005_021ec298_usa_m2c_objects_sweep_sp2p4_args(void *arg0) {
    target_0220185c(arg0, 2, 0, 1);
    target_021fbcd8(arg0, M2C_FIELD(&target_02205a20, const Copy2 *, 0x0), 1);
    target_02202800(arg0, M2C_FIELD(&target_02205a18, const Copy2 *, 0x0));
}

void ov005_021ec8c4_usa_m2c_objects_sweep_sp2p4_args(void *arg0) {
    target_021fbcd8(arg0, M2C_FIELD(&target_02205a00, const Copy2 *, 0x0), 0);
    target_02202800(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ov005_021ecc58_usa_m2c_objects_sweep_sp2p4_args(void *arg0, M2C_UNK arg1) {
    target_021fbd50(arg0, arg1, M2C_FIELD(&target_022059c0, const Copy2 *, 0x0), 0);
}

void ov005_021ecc78_usa_m2c_objects_sweep_sp2p4_args(void *arg0) {
    target_021fbd50(arg0, 0, M2C_FIELD(&target_022059b8, const Copy2 *, 0x0), 0);
}

