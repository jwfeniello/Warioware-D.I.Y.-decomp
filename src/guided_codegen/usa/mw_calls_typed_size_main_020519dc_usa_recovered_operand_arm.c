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
M2C_UNK * target_02051608(void);
s32 target_02050664_a2485757849(s32, s32);
s32 target_02050664_a661319252(void);
s32 target_02051770(void *);
void  target_0205052c_a1(s32);
void  target_02050538_a1(s32);
void  target_02050538_a2(s32, s32);
void target_0205a01c(void);

void main_020519dc_usa_recovered_operand(void *arg0, s32 arg1) {
    M2C_UNK (*temp_r1)(s32);
    s32 *temp_r0;
    s32 *temp_r1_2;
    s32 var_r1;
    s32 var_r6;

    temp_r0 = target_02051608();
    var_r6 = -1; M2C_FIELD(arg0, s32 *, 0x1C) = 1;
    M2C_FIELD(arg0, s32 *, 0x10) = 1;
    M2C_FIELD(arg0, s32 *, 0x14) = 1;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    
    M2C_FIELD(arg0, s32 *, 8) = target_02050664_a2485757849((s32) temp_r0, 1);
    temp_r1 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x24);
    if (temp_r1 != NULL) {
        temp_r1(M2C_FIELD(arg0, s32 *, 0x20));
    }
    target_0205052c_a1((s32) (((void *)temp_r0) + 0x10));
    var_r1 = 0;
loop_3:
    if (M2C_FIELD(&temp_r0[var_r1], s32 *, 0x28) == 0) {
        var_r6 = var_r1;
    } else {
        var_r1 += 1;
        if (var_r1 < 0x28) {
            goto loop_3;
        }
    }
    temp_r1_2 = &temp_r0[var_r6];
    M2C_FIELD(temp_r1_2, void **, 0x28) = arg0;
    target_02050538_a2((s32) (((void *)temp_r0) + 0x10), (s32) temp_r1_2);
}
