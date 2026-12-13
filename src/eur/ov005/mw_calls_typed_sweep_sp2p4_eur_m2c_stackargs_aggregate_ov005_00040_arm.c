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
extern M2C_UNK target_02207320;
extern void *target_021a3834;
s32 target_0201dd54(void *);
s32 target_0201e248(void *);
s32 target_02203e34(void *);
void target_02200b5c(void *);
void target_02200c18(void *);

void ov005_021e5c14_eur_m2c_stackargs_sweep_sp2p4_aggregate(void *arg0) {
    s32 temp_r0;
    s32 var_r4;
    void *temp_r5;

    if (target_02203e34(arg0) == 0) {
        return;
    }
    var_r4 = 0;
    temp_r5 = target_021a3834;
    temp_r0 = target_0201dd54(temp_r5);
    if ((temp_r0 != 2) && (temp_r0 != 3) && (temp_r0 != 4)) {

    } else {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        target_02200c18(arg0);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02207320, const Copy2 *, 0x140);
        return;
    }
    if (target_0201e248(temp_r5) == 0) {
        return;
    }
    target_02200b5c(arg0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02207320, const Copy2 *, 0x138);
}

