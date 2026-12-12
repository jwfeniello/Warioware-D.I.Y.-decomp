/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneOverlaysAndInit main_020273f0_usa_typed
#define ClearTileCellAndUpdate main_02028b6c_usa_typed
#define ResetTileRowAndPointer main_0202b428_usa_typed
#define LoadSceneOverlays target_02027794
#define DoNothing_021e0bb8 target_021e0bb8
#define UpdateTileCellData target_02028b90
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
extern int LoadSceneOverlays();
extern int DoNothing_021e0bb8();
extern void UpdateTileCellData();

int  LoadSceneOverlaysAndInit(int a1, int a2)
{
  int result; 

  result = LoadSceneOverlays(a1, a2);
  if ( a2 == 7 )
    return DoNothing_021e0bb8(result);
  return result;
}

void  ClearTileCellAndUpdate(int a1, int a2, int a3)
{
  int v3; 

  v3 = a1 + 182 * a2 + 2 * a3 + 1536;
  *(u16 *)(v3 + 224) = 0;
  UpdateTileCellData(a1, a2, a3, v3);
}

void  ResetTileRowAndPointer(int a1, int a2)
{
  *(u16 *)(a1 + 182 * a2 + 1940) = -8192;
  *(u32 *)(a1 + 166700) = a1 + 77824;
}

