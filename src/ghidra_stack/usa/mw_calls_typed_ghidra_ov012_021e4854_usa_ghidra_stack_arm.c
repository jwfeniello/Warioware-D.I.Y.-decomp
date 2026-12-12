/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectObjectPreviewSlot ov012_021e4854_usa_ghidra_stack
#define SetAnimationActive target_0200ee2c
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define LoadObjectPreviewFrames target_021e7208
#define UpdateObjectCapacityIndicator target_021e9488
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
extern u8 target_021a2c98[];
extern void PlaySoundEffect();
extern void SetAnimationActive();
extern void MoveSpriteToObjectPos();
extern void LoadObjectPreviewFrames();
extern void target_021e896c();
extern void UpdateObjectCapacityIndicator();

void SelectObjectPreviewSlot(undefined *arg0,undefined *arg1)

{
  if (arg0[0x5ec8] == arg1[0xbc]) {
    return;
  }
  PlaySoundEffect(arg0 + 0x285c,0xe);
  arg0[0x5ec8] = arg1[0xbc];
  MoveSpriteToObjectPos(arg0 + 0x5e0c,arg1,8,4);
  (*(u32 *)target_021a2c98) = (uint)(byte)arg1[0xbc];
  LoadObjectPreviewFrames(arg0);
  target_021e896c(arg0,(*(u32 *)target_021a2c98),0);
  SetAnimationActive(arg0 + 0xcca4,0);
  SetAnimationActive(arg0 + 0xd05c,0);
  UpdateObjectCapacityIndicator(arg0);
  return;
}

