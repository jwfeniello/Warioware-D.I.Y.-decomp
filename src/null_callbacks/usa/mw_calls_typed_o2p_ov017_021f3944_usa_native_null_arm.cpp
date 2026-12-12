/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameAnimationControls ov017_021f3944_usa_native_null
#define GetObjectAnimationByte16 target_02031458
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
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

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" M2C_UNK target_021cad24;
extern "C" s32 GetObjectAnimationByte16(s32, s32, s32);
extern "C" s32 target_021a2bcc;
extern "C" s32 target_021a2c8c;
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetEntryAnimation(void *, s32, s32);

extern "C" void UpdateFrameAnimationControls(void *arg0) {
    s32 var_r8;

    if (GetObjectAnimationByte16(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c) <= 1) {
        var_r8 = 0;
        M2C_FIELD(arg0, u8 *, 0x1CDA8) = 0U;
        do {
            SetControlVisibility((void *) ((var_r8 * 0xD8) + (s32) (((u8 *)arg0) + 0xEFF8)), 1);
            var_r8 += 1;
        } while (var_r8 < 4);
        M2C_FIELD(arg0, Callback *, 0xEF7C) = 0;
        SetSpriteAnimationIndex(((u8 *)arg0) + 0xCA48, 0x178);
        return;
    }
    SetEntryAnimation(((u8 *)arg0) + 0xC980, (s32) M2C_FIELD(arg0, u8 *, 0x1CDA8), 0);
}

