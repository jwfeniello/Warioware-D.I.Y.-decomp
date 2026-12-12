/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTextEditorTilemaps ov008_021e2ea0_usa_ghidra
#define LoadScreenTilemap target_02009380
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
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
extern u8 target_021a0ad0[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021a2c34[];
extern u8 target_021e56e8[];
extern u8 target_021e56f4[];
extern u8 target_021e63a4[];
extern void LoadTwoResources();
extern void FillTilemapRange();
extern void LoadScreenTilemap();

void LoadTextEditorTilemaps(void)

{
  LoadTwoResources((undefined *)((u32)target_021e63a4));
  LoadScreenTilemap((undefined *)((u32)target_021a0ad0),*(int *)((*(s32 *)target_021a2c34) * 4 + ((u32)target_021e56e8)),0,0);
  FillTilemapRange((undefined *)((u32)target_021a0b20),0);
  LoadScreenTilemap((undefined *)((u32)target_021a0b48),*(int *)((*(s32 *)target_021a2c34) * 4 + ((u32)target_021e56f4)),0,0);
  return;
}

