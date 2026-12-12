/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadStoragePaletteAndTextures ov004_021e2fcc_usa_ghidra
#define FreeHeapLocked target_0200274c
#define LoadBackgroundGraphicsFromHeader target_02008154
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadTwoResources target_0200136c
#define InitPaletteBuffers target_02007de0
#define LoadBackgroundDefault target_02007f08
#define InitResourceBufferPool target_0200ac60
#define LoadSceneCharResource target_0200aff0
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
extern u32 * LoadAndRegisterPaletteFile();
extern u32 * LoadAndRegisterTextureFile();
extern u32 target_021a0a6c;
extern u32 target_021a0b70;
extern u32 target_021f0db8;
extern u32 target_021f0fec;
extern u32 target_021f0ffc;
extern u32 target_021f1010;
extern u32 target_021f1020;
extern void LoadTwoResources();
extern void FreeHeapLocked();
extern void InitPaletteBuffers();
extern void LoadBackgroundDefault();
extern void LoadBackgroundGraphicsFromHeader();
extern void InitResourceBufferPool();
extern void LoadSceneCharResource();

void LoadStoragePaletteAndTextures(undefined *arg0)

{
  undefined *puVar1;
  
  LoadTwoResources((undefined *)((u32)&target_021f0db8));
  InitPaletteBuffers(((u32)&target_021a0a6c));
  LoadBackgroundGraphicsFromHeader(0x18);
  LoadBackgroundGraphicsFromHeader(0x28);
  InitResourceBufferPool((undefined *)((u32)&target_021a0b70));
  if (*(int *)(arg0 + 0x2c40) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x2c40));
    *(undefined4 *)(arg0 + 0x2c40) = 0;
  }
  if (*(int *)(arg0 + 0x2c44) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x2c44));
    *(undefined4 *)(arg0 + 0x2c44) = 0;
  }
  LoadBackgroundDefault(((u32)&target_021a0a6c),0x38,((u32)&target_021f0fec),0);
  LoadSceneCharResource(0x30,((u32)&target_021f0ffc),0,1);
  puVar1 = LoadAndRegisterPaletteFile((int)(arg0 + 0x2c48),((u32)&target_021f1010),0);
  *(undefined **)(arg0 + 0x2c40) = puVar1;
  puVar1 = LoadAndRegisterTextureFile((int)(arg0 + 0x2c4c),((u32)&target_021f1020),0);
  *(undefined **)(arg0 + 0x2c44) = puVar1;
  return;
}

