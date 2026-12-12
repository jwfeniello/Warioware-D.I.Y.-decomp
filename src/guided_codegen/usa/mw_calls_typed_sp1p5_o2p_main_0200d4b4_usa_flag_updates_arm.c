/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAnimationTimer_0200d4b4 main_0200d4b4_usa_flag_updates
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
#define InterpolateQuadratic target_0200c4e8
#define CubicInterpolate target_0200c51c
#define InterpolateCosineEnvelope target_0200c574
#define InterpolateSquaredPhaseEnvelope target_0200c614
#define EvaluateCubicCurve target_0200c6c0
#define EvaluateFloatCurveSegment target_0200c734
#define InterpolateBounceOut target_0200c8a8
#define Printf target_020aaedc
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetTouchPosition target_020059b4
#define InitSoundHandle target_02005b54
#define ConstructAnimation target_0200ccd0
#define InterpolateQuadraticInOut target_0200ca50
#define InterpolateCubicInOut target_0200cab0
#define InitAnimationTrack target_0200cd1c
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define AbortProgram target_020a78d0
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c97d8;
extern s32 target_020b3d50();
extern s32 target_020c04f0;
extern s32 target_020c06dc;
s16 GetTouchOffsetX(void *);
s16 GetTouchOffsetY(void *);
s32 InterpolateQuadratic(s32, s32, s32, s32, s32);
s32 CubicInterpolate(s32, s32, s32, s32, s32);
s32 InterpolateCosineEnvelope(s32, u16, s32, s32, s32);
s32 InterpolateSquaredPhaseEnvelope(s32, u16, s32, s32, s32);
s32 EvaluateCubicCurve(s32, u16, s32, s32, s32);
s32 EvaluateFloatCurveSegment(s32, u16, s32, s32, s32);
s32 InterpolateBounceOut(s32, u16, s32, s32, s32);
s32 Printf(M2C_UNK *);
s32 _s32_div_f(s32, s32);
s32 RuntimeU32Div(s32, s32);
u16 * GetTouchPosition(void *);
void * InitSoundHandle(void *);
void * ConstructAnimation(void *);
void InterpolateQuadraticInOut(s32, u16, s32, s32, s32);
void InterpolateCubicInOut(s32, u16, s32, s32, s32);
void InitAnimationTrack(void *);
void PushAnimationKeyframe(void *, u16, s16, s16, s16, u8, u8, s16);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void AbortProgram(void);

void ResetAnimationTimer_0200d4b4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, u8 *, 0x1C) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C) & ~0x20);
    M2C_FIELD(arg0, s16 *, 0x10) = -2;
    M2C_FIELD(arg0, s16 *, 0x18) = 0;
    {M2C_FIELD(arg0, u8 *, 0x1C) &= ~8;M2C_FIELD(arg0, u8 *, 0x1C) = M2C_FIELD(arg0, u8 *, 0x1C) & ~0x10;}
}
