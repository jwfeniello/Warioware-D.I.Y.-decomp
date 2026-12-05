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

struct Data_func_02005950_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_func_020059b4_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_func_02040520_arg0 {
    u8 padding_0[39326];
    u8 field_999e;
};
extern struct Data_func_02005950_arg0 target_020c97d8;
u16 * target_020059b4(struct Data_func_020059b4_arg0 *);

void main_02040520_usa_narrow_args(struct Data_func_02040520_arg0 *arg0) {
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r6;

    if (arg0->field_999e == 0) {
        return;
    }
    temp_r4 = M2C_FIELD(arg0, s16 *, 0x9544);
    temp_r4_2 = *target_020059b4((struct Data_func_020059b4_arg0 *) &target_020c97d8) - temp_r4;
    temp_r6 = M2C_FIELD(arg0, s16 *, 0x9546);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x9534), M2C_UNK (**)(u8 *, s16, s16), 0x28)(&arg0->padding_0[0x134] + 0x9400, temp_r4_2, (s16) (M2C_FIELD(target_020059b4((struct Data_func_020059b4_arg0 *) &target_020c97d8), u16 *, 2) - temp_r6));
}

