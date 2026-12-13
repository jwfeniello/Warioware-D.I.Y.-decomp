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
typedef unsigned short u16;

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

