/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsObjectAnimationNameTaken main_020318e8_usa_flowtables
#define HasObjectAnimationFrames target_0203099c
#define strcmp target_020ab570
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


s32 HasObjectAnimationFrames(s32, s32, s32);
s32 strcmp(u8 *, u8 *);

s32 IsObjectAnimationNameTaken(s32 arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 var_r7;

    for (var_r7 = 0; var_r7 < 4; var_r7 += 1) {
    if ((var_r7 != arg3) && (HasObjectAnimationFrames(arg0, arg2, var_r7) != 0) && (strcmp((u8 *) ((var_r7 * 0x1C) + ((arg2 * 0x88) + (arg0 + 0xB11F))), (u8 *) arg1) == 0)) {
        return 1;
    }
    }
    return 0;
}

