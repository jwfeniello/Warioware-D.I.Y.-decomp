/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructChannelManager main_02019744_usa_affine
#define ConstructChannelObject target_020196e4_a1
#define ConstructChannel target_02019710
#define DestructBlockBase_02019878 target_02019878
#define ConstructArrayElements target_020b5f70_a5
#define ClearChannelSlots target_0201abac_a1
#define ClearFields0CTo14 target_0201a85c_a1
#define ResetChannelSlotArray target_0201aef4_a1
#define InitChannelRecords target_0201b32c_a1
#define ClearAllChannelEntries target_0201c3c8_a1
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
extern s32 ClearChannelSlots(s32);
extern u32 * ConstructChannelObject(u32 *);
extern u32 * ConstructChannel();
extern u32 * DestructBlockBase_02019878();
extern u8 target_020c09b8[];
extern void ClearFields0CTo14(u32);
extern void ResetChannelSlotArray(s32 *);
extern void InitChannelRecords(s32 *);
extern void ClearAllChannelEntries(void *);
extern void ConstructArrayElements(void *, s32, s32, void *, void *);

void * ConstructChannelManager(void *arg0)

{
  int iVar1;
  int iVar2;
  
  *(undefined4 *)arg0 = ((u32)target_020c09b8);
  ConstructChannelObject((uint *)((int)arg0 + 0x8f4));
  ConstructChannelObject((uint *)((int)arg0 + 0x944));
  ConstructArrayElements((void *)((int)arg0 + 0x994),0x10,0x5c,ConstructChannel,DestructBlockBase_02019878);
  ConstructArrayElements((void *)((int)arg0 + 0xf54),0x10,0x5c,ConstructChannel,DestructBlockBase_02019878);
  *(undefined1 *)((int)arg0 + 4) = 0x10;
  *(undefined4 *)((int)arg0 + 8) = 0;
  ClearFields0CTo14((uint)arg0);
  ClearChannelSlots((int)arg0);
  ResetChannelSlotArray(arg0);
  InitChannelRecords(arg0);
  for (iVar2=0; iVar2<0x10; ++iVar2) {
    *((undefined4 *)(((u8 *)arg0 + iVar2 * 4) + 0x15e0)) = 0;
  }
  *(undefined4 *)((int)arg0 + 0x1620) = 0;
  *(undefined4 *)((int)arg0 + 0x1624) = 0;
  *(undefined4 *)((int)arg0 + 0x1628) = 0;
  *(undefined4 *)((int)arg0 + 0x162c) = 0;
  *(undefined4 *)((int)arg0 + 0x1630) = 0;
  ClearAllChannelEntries(arg0);
  for (iVar2=0; iVar2<0x10; ++iVar2) {
    *((undefined4 *)(((u8 *)arg0 + iVar2 * 4) + 0x16d4)) = 0;
  }
  *(undefined4 *)((int)arg0 + 0x1714) = 1;
  return arg0;
}

