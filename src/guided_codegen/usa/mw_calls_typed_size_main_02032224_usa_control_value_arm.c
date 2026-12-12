/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsPaintLayerNonEmpty main_02032224_usa_control_value
#define SetSpriteAnimationIndex target_0200aa2c
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectAnimationByte16 target_02031458
#define RuntimeU32Div target_020b4174
#define UpdateObjectAnimationRecord target_02033140
#define _s32_div_f target_020b3f68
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
M2C_UNK SetSpriteAnimationIndex();
extern M2C_UNK target_020b7d60;
extern u64 target_020b4174_pair();
s32 GetObjectAnimationByte15();
s32 GetObjectAnimationByte16();
s32 RuntimeU32Div();
u32 UpdateObjectAnimationRecord();
u8 _s32_div_f();

s32 IsPaintLayerNonEmpty(s32 arg0, s32 arg1) {
    u32 var_r1;
    s32 temp_r0;
    s32 *var_r2;

    if ((arg1 < 0) || (arg1 >= 4)) {
        return 0;
    }
    var_r2 = arg0 + 0x100 + (arg1 * 0xC00);
    var_r1 = 0;
    while (var_r1 < 0x300U) {
        temp_r0 = *var_r2;
        var_r2++;
        if (temp_r0 != 0) {
            return 1;
        }
        var_r1 += 1;
    }
    return 0;
}
