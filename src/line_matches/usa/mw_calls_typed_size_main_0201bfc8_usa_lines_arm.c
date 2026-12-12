/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelRecordQueue_0201bfc8 main_0201bfc8_usa_lines
#define SetRecordAndSize target_0201b79c_a2
#define FindChannelSlotById target_0201bf60_a2
#define ClearChannelRecord target_0201b554_a2
#define CopyChannelRecord target_020196a0_a2
#define ReleaseChannelSlotByPointer target_02019b7c_a2
#define EnqueueChannelRecord target_0201b9c4_a2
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
extern s32 SetRecordAndSize(u32 *, s32);
extern s32 FindChannelSlotById(s32, s32);
extern u32 ClearChannelRecord(u32, u32);
extern void * CopyChannelRecord(void *, u8 *);
extern void ReleaseChannelSlotByPointer(void *, void *);
extern void EnqueueChannelRecord(s32, u8 *);

void UpdateChannelRecordQueue_0201bfc8(int *arg0,void *arg1)

{
  bool bVar1;
  uint *arg0_00;
  uint uVar2;
  bool bVar3;
  uchar auStack_30 [24];
  
  bVar1 = false;
  bVar3 = *(u16 *)((int)arg1 + 0x14) != 0;
  if (arg0[0x22b] != 0) {
    if (bVar3) {
      CopyChannelRecord(auStack_30,arg1);
    }
    arg0_00 = (uint *)FindChannelSlotById((int)arg0,(int)arg1);
    if (arg0_00 != (uint *)0x0) {
      ReleaseChannelSlotByPointer(arg0,arg0_00);
      SetRecordAndSize(arg0_00,0);
    }
    for (uVar2 = 0; uVar2 < arg0[0x22b] - 1U; uVar2 = uVar2 + 1) {
      if ((bVar1) || ((void *)arg0[uVar2 + 0x1eb] == arg1)) {
        bVar1 = true;
        arg0[uVar2 + 0x1eb] = arg0[uVar2 + 0x1ec];
      }
    }
    arg0[0x22b] = arg0[0x22b] - 1U;
    ClearChannelRecord((uint)arg0,(uint)arg1);
    if (bVar3) {
      EnqueueChannelRecord((int)arg0,auStack_30);
    }
  }
  return;
}

