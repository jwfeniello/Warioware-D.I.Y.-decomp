/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTrackIndicatorSprite ov018_021eb0cc_usa_local
#define SetSpriteAnimationIndex target_0200aa2c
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


extern s32 target_021a2c48;
extern u8 target_020c0b57;
void SetSpriteAnimationIndex(void *, s16);

void UpdateTrackIndicatorSprite(void *arg0) {
    s32 var_r1;
    s32 var_r1_2;

    if ((target_020c0b57 != 0) && (M2C_FIELD(arg0, u8 *, 0x2BE68) == 0)) {
        var_r1 = 0xAB;
    } else {
        var_r1 = 0x99;
    }
    SetSpriteAnimationIndex(arg0 + 0xA94C, var_r1);
    if ((target_020c0b57 != 0) && (M2C_FIELD(arg0, u8 *, 0x2BE68) == 0)) {
        var_r1_2 = (target_021a2c48 * 0x18) + 0x3A;
    } else {
        var_r1_2 = 0x72;
    }
    M2C_FIELD(arg0, s16 *, 0xA89A) = var_r1_2;
}

