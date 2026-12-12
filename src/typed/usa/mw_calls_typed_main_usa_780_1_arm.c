/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteTileRegionIfLoaded main_0203416c_usa_typed
#define PopScriptCallStack main_0203502c_usa_typed
#define CopyRecord target_02034ca8
#define WritePackedTileRegion target_01ff8bc4
#define LoadScriptTableAndCountEntries target_02034a4c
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
extern int * CopyRecord();
extern void WritePackedTileRegion();
extern void LoadScriptTableAndCountEntries();

void  WriteTileRegionIfLoaded(void *a1)
{
  int v1; 

  v1 = *((u32 *)a1 + 1);
  if ( v1 != 0 )
    WritePackedTileRegion((char *)a1 + 4332, (unsigned char *)(v1 + 256));
}

void  PopScriptCallStack(void *a1)
{
  int v2; 
  int v3; 

  v2 = *((u32 *)a1 + 51);
  if ( v2 > 0 )
  {
    v3 = v2 - 1;
    *((u32 *)a1 + 51) = v3;
    *((u32 *)a1 + 52) = *((u32 *)a1 + 2 * v3 + 35);
    *((u32 *)a1 + 53) = *((u32 *)a1 + 2 * *((u32 *)a1 + 51) + 36);
    LoadScriptTableAndCountEntries(a1);
    CopyRecord((int *)a1 + 2, (int *)(*((u32 *)a1 + 1) + 68 * *((u32 *)a1 + 53)));
  }
}

