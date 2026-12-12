/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTextEditorModeSprites main_0203c72c_usa_boundedarrays
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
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


M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();

void UpdateTextEditorModeSprites(void *arg0) {
    struct ObjectArray_arg0_6450_170_3 { u8 before[25680]; u8 items[3][368]; };
    s32 temp_r3;
    s32 var_r1;
    s32 var_r4;
    s32 var_r4_2;

    var_r4 = 0;
    do {
        if (M2C_FIELD(arg0, s32 *, 0xB4D0) == 0) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility((var_r4 * 0x170) + (arg0 + 0x6450), var_r1);
        var_r4 += 1;
    } while (var_r4 < 3);
    var_r4_2 = 0;
    do {
        SetSpriteAnimationIndex((s32)(((struct ObjectArray_arg0_6450_170_3 *)arg0)->items[var_r4_2]) + 0xC8, (s16) ((var_r4_2 * 2) + 0xA));
        var_r4_2 += 1;
    } while (var_r4_2 < 3);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0xB4D4);
    SetSpriteAnimationIndex((temp_r3 * 0x170) + (s32) (arg0 + 0x6450) + 0xC8, (s16) ((temp_r3 * 2) + 0xB));
}

