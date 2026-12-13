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

struct Data_func_02094004_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_02094034_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_02094100_arg0 {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_ov005_022046ec_arg0 {
    u8 padding_0[312828];
    u8 field_4c5fc;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 target_02094004(struct Data_func_02094004_arg0 *);
s32 target_02094034(struct Data_func_02094034_arg0 *);
s32 target_02094100(struct Data_func_02094100_arg0 *);

void ov005_022046ec_eur_m2c_records_members_sweep_sp2p4_natural(struct Data_func_ov005_022046ec_arg0 *arg0) {
    if (arg0->field_4c5fc == 0) {
        return;
    }
    if (target_02094034((struct Data_func_02094034_arg0 *) &arg0->padding_0[0x4BD3C]) == 0) {
        target_02094100((struct Data_func_02094100_arg0 *) &arg0->padding_0[0x4BD3C]);
        target_02094004((struct Data_func_02094004_arg0 *) &arg0->padding_0[0x4BD3C]);
    }
    arg0->field_4c5fc = 0;
}

