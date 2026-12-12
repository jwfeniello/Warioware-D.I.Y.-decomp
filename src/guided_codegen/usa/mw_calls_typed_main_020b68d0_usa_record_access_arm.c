/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemClear main_020b68d0_usa_record_access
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c1478;
extern M2C_UNK target_020c167c;
extern M2C_UNK target_020c16bc;
extern M2C_UNK target_020c16fc;
extern M2C_UNK target_020c173c;
extern M2C_UNK target_020c177c;
extern M2C_UNK target_020c17bc;
extern M2C_UNK target_020c17fc;

void * MemClear(s8 *arg0, s32 arg1) {
    s32 var_r1;
    s8 *var_r3;

    var_r1 = arg1;
    var_r3 = arg0;
    if ((arg0 != NULL) && (var_r1 != 0)) {
        do {
            *var_r3 = 0;
            var_r3 += 1;
            var_r1 -= 1;
        } while (var_r1 != 0);
    }
    return arg0;
}
