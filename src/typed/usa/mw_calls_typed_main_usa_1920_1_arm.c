/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsReadyAndNotBusy main_020a59b4_usa_typed
#define SendWmCommand11 main_0209bc68_usa_typed
#define SendWmCommand12 main_0209c270_usa_typed
#define GetTouchStateResult main_0209e1fc_usa_typed
#define AllocateWirelessCommandBuffer main_0209e078_usa_typed
#define StoreIfNonNullAndReturn main_0209b674_usa_typed
#define IsNetInitialized main_020a5474_usa_typed
#define RunWithHandlerAndGetResult target_0209b9ac
#define DC_InvalidateRange target_02093df0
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
extern int target_02093a10();
extern int target_02093ab4();
extern int RunWithHandlerAndGetResult();
extern int target_020a59dc();
extern int target_020a59f4();
extern void DC_InvalidateRange();

int  IsReadyAndNotBusy()
{
  return target_020a59f4() != 0 && target_020a59dc() == 0;
}

int  SendWmCommand11(int a1)
{
  return RunWithHandlerAndGetResult(17, (unsigned short)a1, 0);
}

int  SendWmCommand12(int a1)
{
  return RunWithHandlerAndGetResult(18, (unsigned short)a1, 0);
}

int  GetTouchStateResult()
{
  if ( (*(u16 *)0x21d7040u) != 0 )
    return 0;
  else
    return 3;
}

int  AllocateWirelessCommandBuffer()
{
  int v1; 

  if ( target_02093a10(((void *)0x21D7048u), &v1, 0) == 0 )
    return 0;
  DC_InvalidateRange(v1, 2);
  if ( (*(u16 *)v1 & 0x8000) != 0 )
    return v1;
  target_02093ab4(((void *)0x21D7048u), v1, 1);
  return 0;
}

int  StoreIfNonNullAndReturn(int a1, int a2)
{
  if ( a2 != 0 )
    *(u32 *)a2 = a1;
  return a1;
}

int  IsNetInitialized()
{
  return (*(u32 *)0x21dd660u) != 0;
}

