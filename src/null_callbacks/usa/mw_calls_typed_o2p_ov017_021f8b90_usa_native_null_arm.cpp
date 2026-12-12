/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetObjectFrameEditor ov017_021f8b90_usa_native_null
#define SeekControlAnimationToEnd target_0200e360
#define OpenObjectFrameEditor target_021f8a0c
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
extern "C" u32 SeekControlAnimationToEnd(void *);
extern "C" void OpenObjectFrameEditor(void *);

extern "C" void ResetObjectFrameEditor(void *arg0) {
    s32 var_r6;

    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg0, Callback *, 0xF88C) = 0;
    OpenObjectFrameEditor(arg0);
    SeekControlAnimationToEnd(((u8 *)arg0) + 0xA918);
    SeekControlAnimationToEnd(((u8 *)arg0) + 0x35B0);
    var_r6 = 0;
    do {
        SeekControlAnimationToEnd((void *) ((var_r6 * 0x170) + (s32) (((u8 *)arg0) + 0x2750)));
        var_r6 += 1;
    } while (var_r6 < 0xA);
}

