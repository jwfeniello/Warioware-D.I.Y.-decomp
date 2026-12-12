/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenRecordSlotAndStartPlayback ov007_021e0d60_usa_relations
#define OpenSelectedRecordSlot target_021e2be8
#define PlaySoundEffect target_02005ba4
#define InitTempoTiming target_020346e8
#define HandleRecordLabelTouch target_021e0e78
#define HideBgLayers_021e2bb4 target_021e2bb4
#define DrawRecordCardLabels target_021e30b0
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
extern void PlaySoundEffect();
extern void InitTempoTiming();
extern void HandleRecordLabelTouch();
extern void HideBgLayers_021e2bb4();
extern void DrawRecordCardLabels();
extern void ComputePlaybackTempoStep();

void OpenRecordSlotAndStartPlayback(undefined *arg0,undefined *arg1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(arg0 + 72000) + ((byte)arg1[0xbc] - 0x26);
  if (iVar1 >= *(int *)(arg0 + 0x11384)) {
    return;
  }
  for (iVar2 = 0; iVar2 < *(int *)(arg0 + 0x11384); iVar2 = iVar2 + 1) {
    if (*(int *)(arg0 + iVar2 * 4 + 0x11c44) == iVar1) {
      *(int *)(arg0 + 0x11c40) = iVar2;
    }
  }
  if ('\0' != arg0[0x19050]) {
    return;
  }
  PlaySoundEffect(arg0 + 0xf350,5);
  HideBgLayers_021e2bb4(arg0);
  iVar1 = OpenSelectedRecordSlot(arg0,*(int *)(arg0 + *(int *)(arg0 + 0x11c40) * 4 + 0x11c44));
  if (0 != iVar1) {
    DrawRecordCardLabels(arg0);
    *(uint *)(arg0 + 0x11f18) = (uint)*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x100);
    if (0xffffffff == *(byte *)(*(int *)(arg0 + 0x11fb0) + 0x101)) {
      iVar1 = 0x78;
    }
    else {
      iVar1 = (uint)*(byte *)(*(int *)(arg0 + 0x11fb0) + 0x101) * 10 + 0x3c;
    }
    *(int *)(arg0 + 0x11f1c) = iVar1;
    InitTempoTiming(arg0 + 0x11f14,0);
    ComputePlaybackTempoStep(arg0);
  }
  HandleRecordLabelTouch(arg0,arg1);
  *(undefined4 *)(arg0 + 0x11f30) = 0;
  return;
}

