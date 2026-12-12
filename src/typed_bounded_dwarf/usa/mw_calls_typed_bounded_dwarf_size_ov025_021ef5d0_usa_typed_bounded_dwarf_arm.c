/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneSpriteTiles ov025_021ef5d0_usa_typed_bounded_dwarf
#define LoadTileResourceAt target_02008fac
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneBackgroundCharData target_02008a28
#define LoadPaletteFromBuffer target_02007b0c
#define CopyTilemapRectangle target_0200906c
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int GetSpriteShapeSizeIndex();
extern int LoadSceneBackgroundCharData();
extern int LoadTileResourceAt();
extern u8 target_021a0a6c[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021f098c[];
extern u8 target_021f0e10[];
extern unsigned int LoadPaletteFromBuffer();
extern void CopyTilemapRectangle();

void  LoadSceneSpriteTiles(void *a1)
{
  int v2; 
  int v3; 

  v2 = GetSpriteShapeSizeIndex(20);
  LoadPaletteFromBuffer((char *)((void *)target_021a0a6c) + 12 * v2, ((void *)target_021f098c), 0);
  v3 = GetSpriteShapeSizeIndex(36);
  LoadPaletteFromBuffer((char *)((void *)target_021a0a6c) + 12 * v3, ((void *)target_021f098c), 0);
  LoadSceneBackgroundCharData(53, ((void *)target_021f0e10), 0, 1);
  CopyTilemapRectangle(((void *)target_021a0ae4), 0, 0, 0x40u, 0x18u, (char *)a1 + 272292, 0, 0);
  CopyTilemapRectangle(((void *)target_021a0b34), 0, 0, 0x40u, 0x18u, (char *)a1 + 272312, 0, 0);
  LoadSceneBackgroundCharData(54, ((void *)target_021f0e10), 0, 1);
  if ( *((u8 *)a1 + 282592) != 0 )
  {
    LoadTileResourceAt((int)((void *)target_021a0af8), 0, (int)a1 + 272492);
    LoadTileResourceAt((int)((void *)target_021a0b48), 0, (int)a1 + 272512);
  }
  else
  {
    LoadTileResourceAt((int)((void *)target_021a0af8), 0, (int)a1 + 272332);
    LoadTileResourceAt((int)((void *)target_021a0b48), 0, (int)a1 + 272352);
  }
}

