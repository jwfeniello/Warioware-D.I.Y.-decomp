/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetField00 target_0204f800
#define GetArrayElement target_0204f808
/* NAMES END */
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
extern s32 *target_021cd454;
s32 GetField00(s32 *);
s32 GetArrayElement(s32 *, s32);
void target_0207057c(void *);

void main_0207084c_usa_m2c_stackargs_sweep_sp2p4_natural(void) {
    s32 var_r5;

    if ((target_021cd454 == NULL) || (GetField00(target_021cd454) == 0)) {
        target_0207057c(NULL);
        return;
    }
    var_r5 = GetField00(target_021cd454) - 1;
    if (var_r5 < 0) {
        return;
    }
    do {
        target_0207057c((void *) GetArrayElement(target_021cd454, var_r5));
        var_r5 -= 1;
    } while (var_r5 >= 0);
}

