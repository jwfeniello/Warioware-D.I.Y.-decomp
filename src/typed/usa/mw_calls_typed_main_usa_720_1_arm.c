/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMicrogameObjectNames main_02030260_usa_typed
#define GetObjectNameString main_02031018_usa_typed
#define IsSpritePixelHit main_02032d90_usa_typed
#define IsObjectSlotUsed target_02030964
#define IsSpritePixelOpaque target_02032e90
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
extern int IsObjectSlotUsed();
extern int IsSpritePixelOpaque();

int  CopyMicrogameObjectNames(int a1, int a2)
{
  int i; 
  char v4; 
  int v5; 

  if ( a2 == 0 )
    return 0;
  for ( i = 0; i < 15; ++i )
  {
    v4 = *(u8 *)(a2 + i + 58870);
    v5 = a1 + i + 57344;
    *(u8 *)(v5 + 1526) = v4;
  }
  return 1;
}

int  GetObjectNameString(int a1, int a2, int a3)
{
  if ( IsObjectSlotUsed(a1, a2) == 0 )
    return 0;
  *(u8 *)(a1 + 136 * a2 + 28 * a3 + 45361) = 0;
  return a1 + 45343 + 136 * a2 + 28 * a3;
}

int  IsSpritePixelHit(void *a1, int a2, int a3)
{
  int v4; 
  int v5; 
  int v6; 

  if ( *((u32 *)a1 + 50) == 0 )
    return 0;
  if ( *((u8 *)a1 + 204) == 0 )
    return 0;
  v4 = 16 * (*((u32 *)a1 + 69) + 1);
  v5 = (short)(a2 + v4 / 2);
  v6 = (short)(a3 + v4 / 2);
  if ( v5 < 0 )
    return 0;
  if ( v5 >= v4 )
    return 0;
  if ( v6 < 0 )
    return 0;
  if ( v6 >= v4 )
    return 0;
  if ( *((u32 *)a1 + 55) == 1 )
    return 1;
  return IsSpritePixelOpaque(a1, v5, v6);
}

