/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectTileUsageCounters ov012_021e5efc_usa_lines
#define DrawNumber target_02037970
#define GetObjectAnimationCapacity target_02031200
#define GetFreeObjectTileCount target_0203135c
#define CopyTilemap target_02008fe0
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
extern u16 GetObjectAnimationCapacity();
extern u16 GetFreeObjectTileCount();
extern u8 target_021a0ae4[];
extern u8 target_021a2c98[];
extern u8 target_021b5d24[];
extern u8 target_021cad24[];
extern void CopyTilemap();
extern void DrawNumber();

void DrawObjectTileUsageCounters(int arg0)

{
  ushort uVar1;
  ushort uVar2;
  int arg3;
  int arg2;
  
  uVar1 = GetFreeObjectTileCount(((u32)target_021b5d24));
  arg3 = 0;
  arg2 = 0;
  do {
    if (*(u8 *)(arg0 + arg2 + 0x1e828) != '\0') {
      uVar2 = GetObjectAnimationCapacity((*(s32 *)(target_021cad24+0xb2c)),(*(s32 *)target_021a2c98),arg2);
      arg3 = arg3 + (uint)uVar2;
    }
    arg2 = arg2 + 1;
  } while (arg2 < 4);
  CopyTilemap((undefined *)((u32)target_021a0ae4),3,5,(undefined *)(arg0 + 0x280c));
  DrawNumber(((u32)target_021a0ae4),9,7,(uint)uVar1,3,0xf);
  DrawNumber(((u32)target_021a0ae4),0x11,7,arg3,3,0xf);
  DrawNumber(((u32)target_021a0ae4),0x19,7,(uint)uVar1 - arg3,4,0xf);
  return;
}

