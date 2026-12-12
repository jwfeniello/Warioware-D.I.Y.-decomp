/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Strlen_020ab40c target_020ab40c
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
extern s8 target_0224f4fc;
extern s8 target_0224f5d4;
s32 target_02092cfc();
s32 target_02211dfc();
s8 * target_020ab7b4();
u32 Strlen_020ab40c();

s32 ov030_02211ae8_usa_refined(s8 *arg0, s8 *arg1, s8 *arg2) {
    s32 temp_r1;
    s32 temp_r4_2;
    s8 *temp_r0;
    s8 temp_r8;
    s8 *temp_r9_2;
    u32 temp_r4;
    u32 temp_r9;
    void *temp_r5;

    temp_r5 = ((void *)arg0) + 0x19F8;
    temp_r4 = Strlen_020ab40c(arg2);
    temp_r9 = Strlen_020ab40c(&target_0224f5d4);
    temp_r4_2 = temp_r4 + ((temp_r9 - 4) + Strlen_020ab40c(arg1));
    temp_r1 = M2C_FIELD(temp_r5, s32 *, 8) - M2C_FIELD(temp_r5, s32 *, 4);
    if (((s32) (temp_r4_2 + 1) > temp_r1) && (target_02211dfc(arg0, temp_r5, (temp_r4_2 - temp_r1) + 1) == 0)) {
        return 1;
    }
    temp_r0 = target_020ab7b4(M2C_FIELD(arg0, s8 **, 0x19F8), &target_0224f4fc);
    temp_r9_2 = ((void *)temp_r0) + 2;
    temp_r8 = M2C_FIELD(temp_r0, s8 *, 2);
    MemMove(&temp_r9_2[temp_r4_2], temp_r9_2, Strlen_020ab40c(temp_r9_2) + 1);
    temp_r9_2[target_02092cfc(temp_r9_2, temp_r4_2 + 1, &target_0224f5d4, (u32) arg1, arg2)] = temp_r8;
    M2C_FIELD(temp_r5, s32 *, 4) = (s32) (M2C_FIELD(temp_r5, s32 *, 4) + temp_r4_2);
    return 0;
}

