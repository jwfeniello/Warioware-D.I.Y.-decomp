/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTextStringBuffer main_0200c034_usa_ast
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
#define GetUtf8SequenceLength target_020011ec
#define InterpolateQuadratic target_0200c4e8
#define CubicInterpolate target_0200c51c
#define InterpolateCosineEnvelope target_0200c574
#define InterpolateSquaredPhaseEnvelope target_0200c614
#define EvaluateCubicCurve target_0200c6c0
#define EvaluateFloatCurveSegment target_0200c734
#define InterpolateBounceOut target_0200c8a8
#define EvaluateAnimationCurve target_0200cb10
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define Printf target_020aaedc
#define Strlen_020ab40c target_020ab40c
#define _fadd target_020b2e10
#define FloatCompareLess target_020b33bc
#define RuntimeFloatDivide target_020b3424
#define FloatToInt target_020b3860
#define IntToFloat target_020b3894
#define RuntimeFloatMul target_020b38dc
#define _fsub target_020b3ac8
#define GetMessageString target_0200c3cc
#define GetTouchHistoryEntry target_02005950
#define GetTouchPosition target_020059b4
#define InitVectorNode_0200dc38 target_0200dc38
#define AdvanceKeyframes target_0200cdc4
#define GetKeyframeVectorCapacity target_0200db7c
#define InitSoundHandle target_02005b54
#define ConstructAnimation target_0200ccd0
#define LoadFile target_02001304
#define LoadTwoResources target_0200136c
#define SwapWords_02001c0c target_02001c0c
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define Alloc target_02002840
#define FreeResourceSlot target_0200c390
#define InterpolateQuadraticInOut target_0200ca50
#define InterpolateCubicInOut target_0200cab0
#define InitAnimationTrack target_0200cd1c
#define SeekKeyframeToEnd target_0200d3d8
#define CopyWidgetVectorEntry target_0200d6f4
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define AbortProgram target_020a78d0
#define MemCopyBytes target_020a8c44
#define strcpy target_020ab428
#define strncpy target_020ab4f0
#define MemClear target_020b68d0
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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
extern s16 GetTouchOffsetX();
extern s16 GetTouchOffsetY();
extern s32 GetUtf8SequenceLength();
extern s32 InterpolateQuadratic();
extern s32 CubicInterpolate();
extern s32 InterpolateCosineEnvelope();
extern s32 InterpolateSquaredPhaseEnvelope();
extern s32 EvaluateCubicCurve();
extern s32 EvaluateFloatCurveSegment();
extern s32 InterpolateBounceOut();
extern s32 EvaluateAnimationCurve();
extern s32 NNSi_G2dFontGetTextWidth();
extern s32 Printf();
extern s32 Strlen_020ab40c();
extern s32 _fadd();
extern s32 FloatCompareLess();
extern s32 RuntimeFloatDivide();
extern s32 FloatToInt();
extern s32 IntToFloat();
extern s32 RuntimeFloatMul();
extern s32 _fsub();
extern s8 * GetMessageString();
extern u16 * GetTouchHistoryEntry();
extern u16 * GetTouchPosition();
extern u32 * InitVectorNode_0200dc38();
extern u32 AdvanceKeyframes();
extern u32 GetKeyframeVectorCapacity();
extern u32 target_020b7544;
extern u32 target_020ba9c0;
extern u32 target_020c03d8;
extern u32 target_020c04cc;
extern u32 target_020c06dc;
extern u32 target_020c97d8;
extern void * InitSoundHandle();
extern void * ConstructAnimation();
extern void LoadFile();
extern void LoadTwoResources();
extern void SwapWords_02001c0c();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void Alloc();
extern void FreeResourceSlot();
extern void InterpolateQuadraticInOut();
extern void InterpolateCubicInOut();
extern void InitAnimationTrack();
extern void SeekKeyframeToEnd();
extern void CopyWidgetVectorEntry();
extern void PushAnimationKeyframe();
extern void UpdateAnimationTimer();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void AbortProgram();
extern void MemCopyBytes();
extern void strcpy();
extern void strncpy();
extern void MemClear();


void InitTextStringBuffer(undefined *arg0)
{
  int iVar1;
  int iVar2;
  iVar2 = 0;
  *((undefined4 *) arg0) = 0;
  *((undefined4 *) (arg0 + 4)) = 0;
  do
  {
    iVar1 = iVar2 * 4;
    *((undefined4 *) ((arg0 + iVar1) + 8)) = 0;
    iVar2 = iVar2 + 1;
  }
  while (iVar2 < 0x11);
  return;
}



