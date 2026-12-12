/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshRecordPlaybackOrder ov007_021e37d0_usa_semantic_lines
#define UpdateSceneControls_021e3714 target_021e3714
#define OpenSelectedRecordSlot target_021e2be8
#define InitTempoTiming target_020346e8
#define DrawRecordCardLabels target_021e30b0
#define BuildRecordPlayOrder target_021e3be4
#define ScrollSelectedRecordIntoView target_021e3f40
#define ComputePlaybackTempoStep target_021e40bc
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
typedef unsigned char uchar;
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
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern s32 OpenSelectedRecordSlot();
extern void InitTempoTiming();
extern void DrawRecordCardLabels();
extern void UpdateSceneControls_021e3714();
extern void BuildRecordPlayOrder();
extern void ScrollSelectedRecordIntoView();
extern void ComputePlaybackTempoStep();

void RefreshRecordPlaybackOrder(undefined *arg0)

{
  int iVar1;
  
  *(undefined4 *)(arg0 + 0x11f30) = 0xb4000;
  if (!(2 == *(int *)(arg0 + 0x11f38))) {
    *(int *)(arg0 + 0x11c40) = *(int *)(arg0 + 0x11c40) + 1;
  }
  else {
    *(undefined4 *)(arg0 + 0x11f30) = 0;
  }
  if (*(int *)(arg0 + 0x11c40) >= *(int *)(arg0 + 0x11384)) {
    if (0 == *(int *)(arg0 + 0x11f38)) {
      UpdateSceneControls_021e3714(arg0);
      *(undefined4 *)(arg0 + 0x11f30) = 0;
    }
    *(undefined4 *)(arg0 + 0x11c40) = 0;
    BuildRecordPlayOrder(arg0,arg0[0x11f3c]);
  }
  iVar1 = OpenSelectedRecordSlot(arg0,*(int *)(arg0 + *(int *)(arg0 + 0x11c40) * 4 + 0x11c44));
  if (!(0 == iVar1)) {
    DrawRecordCardLabels(arg0);
    *(uint *)(arg0 + 0x11f18) = (uint)*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x100);
    if (0xffffffff == *(byte *)(*(int *)(arg0 + 0x11fb0) + 0x101)) {
      iVar1 = 0x78;
    }
    else {
      iVar1 = (uint)*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x101) * 10 + 0x3c;
    }
    *(int *)(arg0 + 0x11f1c) = iVar1;
    ComputePlaybackTempoStep(arg0);
  }
  else {
    UpdateSceneControls_021e3714(arg0);
  }
  InitTempoTiming(arg0 + 0x11f14,0);
  ScrollSelectedRecordIntoView(arg0);
  return;
}

