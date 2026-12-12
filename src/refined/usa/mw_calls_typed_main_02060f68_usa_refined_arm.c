/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemMove target_020a8c64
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


M2C_UNK MemMove();
extern s32 target_02060c04();

s32 main_02060f68_usa_refined(s32 **arg0, s32 arg1, void *arg2, s32 *arg3, s32 arg4, M2C_UNK *arg5) {
    s32 sp18;
    s32 sp14;
    s32 *sp10;
    void *spC;
    s32 temp_r0;
    s32 var_r11;
    s32 var_r4;
    s32 var_r5;
    s8 *temp_r6;
    s32 var_r7;

    var_r11 = M2C_FIELD(arg2, s32 *, 8);
    var_r7 = M2C_FIELD(arg2, s32 *, 0xC);
    temp_r6 = M2C_FIELD(arg2, s8 **, 0);
    spC = arg2;
    sp10 = arg3;
    var_r5 = var_r11 - var_r7;
    var_r4 = 0;
    if (var_r5 == 0) {
        return 0;
    }
loop_2:
    temp_r0 = target_02060c04(arg0, arg1, temp_r6 + (var_r7 + var_r4), var_r5, &sp18, &sp14, arg5);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if (sp14 != 0) {
        var_r5 -= sp14;
        var_r4 += sp14;
    }
    if ((sp14 != 0) && (var_r5 != 0)) {
        goto loop_2;
    }
    if (arg4 != 0) {
        if (var_r4 > 0) {
            MemMove(temp_r6, temp_r6 + var_r4, var_r5 + 1);
            var_r11 -= var_r4;
        }
    } else {
        var_r7 += var_r4;
    }
    M2C_FIELD(spC, s32 *, 8) = var_r11;
    M2C_FIELD(spC, s32 *, 0xC) = var_r7;
    if (sp10 != NULL) {
        *sp10 = sp18;
    }
    return 0;
}

