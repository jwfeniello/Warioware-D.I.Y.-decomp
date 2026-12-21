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
M2C_UNK target_021f3efc_a1004();
extern M2C_UNK target_020c08ec_a1002;
extern M2C_UNK target_02207320_a1007;
extern void *target_021a3890_a1003;
s32 target_02026484_a1000();
s32 target_020267b0_a1001();
s32 target_021f7348_a1005();
s32 target_02203e34_a1006();



void ov005_021f7a00_eur_family(void *arg0) {
    s32 var_r0;

    target_021f3efc_a1004(arg0, 1);
    if (M2C_FIELD(target_021a3890_a1003, u8 *, 0x1D90) != 0) {
        return;
    }
    if (target_02203e34_a1006(arg0) == 0) {
        return;
    }
    if (target_020267b0_a1001(target_02026484_a1000(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    target_02026484_a1000();
    if (target_021f7348_a1005(arg0) != 0) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02207320_a1007, const Copy2 *, 0x400);
        return;
    }
    M2C_FIELD(target_021a3890_a1003, s8 *, 0) = 1;
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_020c08ec_a1002, const Copy2 *, 0x0);
}
