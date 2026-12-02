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


M2C_UNK target_0205052c();
M2C_UNK target_02050538();
M2C_UNK target_0205a01c();
extern s32 target_02051608();
extern s32 target_02051770();
u32 target_02050664();

void main_02051894_usa_call_order(u32 arg0) {
    M2C_UNK temp_r0;
    s32 var_r6;
    u32 temp_r7;
    s32 var_r8;
    void *temp_r0_2;
    temp_r0 = target_02051608();

    var_r8 = 1;
    if (M2C_FIELD(temp_r0, s32 *, 8) == 0) {
        return;
    }
    target_0205052c(temp_r0 + 0x10);
    temp_r7 = target_02050664();
    var_r6 = 0;
loop_3:
    temp_r0_2 = M2C_FIELD((temp_r0 + (var_r6 * 4)), void **, 0x28);
    if (temp_r0_2 != NULL) {
        var_r8 = 0;
        if (M2C_FIELD(temp_r0_2, s32 *, 0xC) == 1) {
            target_02051770(temp_r0_2);
        }
    }
    if ((arg0 == 0) || ((u32) (target_02050664() - temp_r7) <= arg0)) {
        var_r6 += 1;
        if (var_r6 < 0x28) {
            goto loop_3;
        }
    }
    if ((M2C_FIELD(temp_r0, s32 *, 0xC) != 0) && (var_r8 != 0)) {
        target_0205a01c();
        M2C_FIELD(temp_r0, s32 *, 0xC) = 0;
    }
    target_02050538(temp_r0 + 0x10);
}
