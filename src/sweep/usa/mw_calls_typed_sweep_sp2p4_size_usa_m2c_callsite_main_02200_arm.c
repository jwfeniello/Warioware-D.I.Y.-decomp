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
s32 target_020504fc(s32 *);
void  target_0205052c_a1(s32);
void  target_02050538_a1(s32);
void target_02051a64(void *);

void main_0205193c_usa_m2c_callsite_sweep_sp2p4_byte_s(void) {
    s32 *temp_r0;
    s32 var_r5;
    void *temp_r0_2;

    temp_r0 = target_02051608();
    if (M2C_FIELD(temp_r0, s32 *, 8) == 0) {
        return;
    }
    target_0205052c_a1((s32) (((void *)temp_r0) + 0x10));
    if (target_020504fc(temp_r0) != 0) {
        target_02050538_a1((s32) (((void *)temp_r0) + 0x10));
        return;
    }
    M2C_FIELD(temp_r0, s32 *, 0xC) = 1;
    var_r5 = 0;
    do {
        temp_r0_2 = M2C_FIELD(&temp_r0[var_r5], void **, 0x28);
        if (temp_r0_2 != NULL) {
            target_02051a64(temp_r0_2);
        }
        var_r5 += 1;
    } while (var_r5 < 0x28);
    target_02050538_a1((s32) (((void *)temp_r0) + 0x10));
}

