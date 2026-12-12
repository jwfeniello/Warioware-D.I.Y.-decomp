/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupMenuSpriteTilemap ov004_021e5fcc_usa_global_method
#define LoadTwoResources target_0200136c_a1
#define SetupSpriteWithResource target_02007a40_a5
#define GetSpriteShapeSizeIndex target_02007eb0_a1
#define ReplaceTransferPromptIfFlagged target_021ee398
#define FillTileGrid target_020095d4_a2
#define LoadScreenTilemap target_02009380_a4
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
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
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
extern "C" s32 LoadTwoResources(s32);
extern "C" s32 SetupSpriteWithResource(s32, s32, s32, s32, s32);
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" u8 target_021a0a6c[];
extern "C" u8 ReplaceTransferPromptIfFlagged[];
extern "C" u8 target_021f0db8[];
extern "C" void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
extern "C" void FillTileGrid(void *, s32);

struct Object_021a0b34 {
    void method_02009380(s32, s32, s32);
};
extern "C" Object_021a0b34 target_021a0b34;
extern "C" void SetupMenuSpriteTilemap(void *arg0,short arg1,uchar arg2)

{
  int iVar1;
  
  LoadTwoResources(((u32)target_021f0db8));
  iVar1 = GetSpriteShapeSizeIndex(0x24);
  SetupSpriteWithResource(iVar1 * 0xc + ((u32)target_021a0a6c),0x160,(int)((u8 *)arg0) + 0x3154,(uint)arg2 << 5,0x20);
  target_021a0b34.method_02009380((s32)(*(int **)(arg1 * 0x14 + ((u32)ReplaceTransferPromptIfFlagged) + (uint)arg2 * 4)), (s32)(0), (s32)(0));
  FillTileGrid((void *)((u32)(&target_021a0b34)),0xb);
  return;
}

