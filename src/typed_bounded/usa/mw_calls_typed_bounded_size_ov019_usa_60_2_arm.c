/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRuleIconSlotsTilemap ov019_021f7dc0_usa_typed_bounded
#define FillTilemapRange target_02008e20
#define LoadTileResourceAt target_02008fac
#define FillTilemapSequence target_02009770
#define DrawRuleIconTiles_021f8574 target_021f8574
#define CopyRuleIconTiles_021f8630 target_021f8630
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
extern u8 target_020c94f4[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b0c[];
extern void FillTilemapRange();
extern void LoadTileResourceAt();
extern void FillTilemapSequence();
extern void DrawRuleIconTiles_021f8574();
extern void CopyRuleIconTiles_021f8630();

void  DrawRuleIconSlotsTilemap(void *a1, int a2, int *a3)
{
  int i; 

  LoadTileResourceAt(((void *)target_021a0ad0), 0, (char *)a1 + 10572);
  FillTilemapRange(((void *)target_021a0b0c), 0);
  FillTilemapSequence(((void *)target_021a0b0c), 2u, 4, 0xB001u, 0x1Cu, 0x14u);
  (*(u32 *)(target_020c94f4 + 0x64)) = 2;
  (*(u32 *)(target_020c94f4 + 0x70)) = 1;
  for ( i = 0; i < a2; ++i )
  {
    if ( *((u8 *)a3 + i) != 0 )
      CopyRuleIconTiles_021f8630((int)a1, i);
  }
  while ( a2 < 6 )
    DrawRuleIconTiles_021f8574((int)a1, a2++);
}

