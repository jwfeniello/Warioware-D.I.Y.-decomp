/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsReadyAndNotBusy main_020a59b4_usa_typed
#define SendWmCommand11 main_0209bc68_usa_typed
#define SendWmCommand12 main_0209c270_usa_typed
#define WMi_CheckInitialized main_0209e1fc_usa_typed
#define AllocateWirelessCommandBuffer main_0209e078_usa_typed
#define StoreIfNonNullAndReturn main_0209b674_usa_typed
#define MBi_IsTaskAvailable main_020a5474_usa_typed
#define RunWithHandlerAndGetResult target_0209b9ac
#define OS_ReceiveMessage target_02093a10
#define OS_JamMessage target_02093ab4
#define CTRDGi_IsAgbCartridgeAtInit target_020a59dc
#define CTRDG_IsExisting target_020a59f4
#define DC_InvalidateRange target_02093df0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

extern int OS_ReceiveMessage();
extern int OS_JamMessage();
extern int RunWithHandlerAndGetResult();
extern int CTRDGi_IsAgbCartridgeAtInit();
extern int CTRDG_IsExisting();
extern void DC_InvalidateRange();

int  IsReadyAndNotBusy()
{
  return CTRDG_IsExisting() != 0 && CTRDGi_IsAgbCartridgeAtInit() == 0;
}

int  SendWmCommand11(int a1)
{
  return RunWithHandlerAndGetResult(17, (unsigned short)a1, 0);
}

int  SendWmCommand12(int a1)
{
  return RunWithHandlerAndGetResult(18, (unsigned short)a1, 0);
}

int  WMi_CheckInitialized()
{
  if ( (*(u16 *)0x21d7040u) != 0 )
    return 0;
  else
    return 3;
}

int  AllocateWirelessCommandBuffer()
{
  int v1; 

  if ( OS_ReceiveMessage(((void *)0x21D7048u), &v1, 0) == 0 )
    return 0;
  DC_InvalidateRange(v1, 2);
  if ( (*(u16 *)v1 & 0x8000) != 0 )
    return v1;
  OS_JamMessage(((void *)0x21D7048u), v1, 1);
  return 0;
}

int  StoreIfNonNullAndReturn(int a1, int a2)
{
  if ( a2 != 0 )
    *(u32 *)a2 = a1;
  return a1;
}

int  MBi_IsTaskAvailable()
{
  return (*(u32 *)0x21dd660u) != 0;
}

