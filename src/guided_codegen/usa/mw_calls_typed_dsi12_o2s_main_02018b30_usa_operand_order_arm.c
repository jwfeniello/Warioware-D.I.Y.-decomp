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
s32 target_02018a0c(void *);
s32 target_02018be8(void *);
u32 target_020189dc(void *, s32);
void target_0201856c(s32);
void target_02018934(void *, u32);
void target_02018b30(void *);
void target_020956d8(void *, u32, u32);




void main_02018b30_usa_operand_order(void *arg0, u32 sp4) {

    u32 *var_r1;

    if (sp4 < (u32) M2C_FIELD(arg0, u32 *, 8)) {
        var_r1 = &sp4;
    } else {
        var_r1 = arg0 + 8;
    }
    M2C_FIELD(arg0, u32 *, 0xC) = (u32) *var_r1;
}
