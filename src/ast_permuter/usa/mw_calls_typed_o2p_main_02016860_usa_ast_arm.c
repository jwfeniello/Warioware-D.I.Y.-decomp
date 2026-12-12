/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupSpriteTileOffset main_02016860_usa_ast
#define FlushCopyGraphicsTiles target_020086d8
#define GetSpriteTileOffset target_02016d7c
#define GetMainSpriteTileOffset target_02016e48
#define GetSubSpriteTileOffset target_02016ef8
#define CopyWidgetVector target_020113c4
#define DestructWidgetList_02011b80 target_02011b80
#define GetCanvasPixel target_01ff8a38
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define GetTiledPixelAddress target_02012d9c
#define Abs_020a7c54 target_020a7c54
#define DynamicCast target_020b6384
#define UpdateChildWidgetsWithTime target_0200fef8
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define GetEntryAt target_0201168c
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define GetVectorLastElementPtr target_0200fff4
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define SetWidgetPosition target_0200e560
#define InitializeReverseResourceCursor target_0200ffb8
#define PopVectorBack_02010008 target_02010008
#define InitializeReverseWidgetEnd target_02010028
#define IteratorAdd target_02010c90
#define EraseWidgetVectorItem target_020112ec
#define UpdateTimerDelta target_0201139c
#define SwapListNodes target_0201147c
#define SetSpriteAnimParams target_020118bc
#define AttachWidgetWithCallbacks target_02011c68
#define SelectNodeEntry target_02011cc8
#define DrawPatternPixel target_02012dc8
#define StampCanvasBrush target_02012e3c
#define DrawCanvasLine target_0201321c
#define DrawCanvasPatternLine target_02013320
#define MemFill32 target_02095568
#define MemCopy32 target_020955c4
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
extern M2C_UNK * CopyWidgetVector();
extern M2C_UNK ** DestructWidgetList_02011b80();
extern s32 GetCanvasPixel();
extern s32 DestroySoundHandle();
extern s32 DestroyMemberAt20();
extern s32 GetTiledPixelAddress();
extern s32 GetSpriteTileOffset();
extern s32 GetMainSpriteTileOffset();
extern s32 GetSubSpriteTileOffset();
extern s32 Abs_020a7c54();
extern s32 DynamicCast();
extern u32 UpdateChildWidgetsWithTime();
extern u32 IteratorNotEqual_0200ffa0();
extern u32 target_020b755c;
extern u32 target_020b755d;
extern u32 target_020ba9c0;
extern u32 target_020ba9c2;
extern u32 target_020c0544;
extern u32 target_020c0594;
extern u32 target_020c07b4;
extern u32 target_020c085c;
extern void * GetEntryAt();
extern void ** DestroyVectorStorage_02001dd4();
extern void *** GetVectorLastElementPtr();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void OperatorDelete_02002878();
extern void FlushCopyGraphicsTiles();
extern void SetWidgetPosition();
extern void InitializeReverseResourceCursor();
extern void PopVectorBack_02010008();
extern void InitializeReverseWidgetEnd();
extern void IteratorAdd();
extern void EraseWidgetVectorItem();
extern void UpdateTimerDelta();
extern void SwapListNodes();
extern void SetSpriteAnimParams();
extern void AttachWidgetWithCallbacks();
extern void SelectNodeEntry();
extern void DrawPatternPixel();
extern void StampCanvasBrush();
extern void DrawCanvasLine();
extern void DrawCanvasPatternLine();
extern void MemFill32();
extern void MemCopy32();


void SetupSpriteTileOffset(undefined *arg0, int arg1, int arg2)
{
  int iVar1;
  int iVar2;
  iVar1 = *((int *) arg0);
  iVar2 = 0;
  if (iVar1 != 0)
  {
    iVar2 = *((int *) (iVar1 + 4));
  }
  if ((iVar1 != 0) && ((*((int *) (iVar1 + 4))) != 0))
  {
    if (((*((uint *) (arg0 + 4))) & 0x30) == 0x30)
    {
      iVar2 = GetMainSpriteTileOffset(arg0);
      iVar1 = GetSubSpriteTileOffset(arg0);
      FlushCopyGraphicsTiles(((*((uint *) (arg0 + 4))) & 0xffffffcf) | 0x10, *((int *) ((*((int *) arg0)) + 4)), iVar2, *((int *) ((*((int *) arg0)) + 8)));
      FlushCopyGraphicsTiles(((*((uint *) (arg0 + 4))) & 0xffffffcf) | 0x20, *((int *) ((*((int *) arg0)) + 4)), iVar1, *((int *) ((*((int *) arg0)) + 8)));
      return;
    }
    iVar2 = GetSpriteTileOffset(arg0, (*((uint *) (arg0 + 4))) & 0x30, arg2);
    FlushCopyGraphicsTiles(*((int *) (arg0 + 4)), *((int *) ((*((int *) arg0)) + 4)), iVar2, *((int *) ((*((int *) arg0)) + 8)));
    return;
  }
  return;
}



