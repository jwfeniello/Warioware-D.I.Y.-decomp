/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MIC_GetLastSamplingAddress main_0209b2dc_usa
#define SendPxiCommandRetry main_0209bce4_usa_call
#define RTCi_ConvertTimeToSecond main_0209ce04_usa_body
#define CARD_IsEnabled main_0209d3a4_usa
#define CARD_Enable main_0209d3cc_usa
#define LockAndSetup main_0209d464_usa_call
#define UnlockAndTeardown main_0209d480_usa_call
#define GetCallbackAddress main_0209db84_usa
#define GetGlobal021d7020 main_0209dc94_usa
#define ClearSharedFlagBit0 main_0209e6a0_usa_call
#define WM_SetIndCallback main_0209e740_usa_call
#define WM_GetAllowedChannel main_0209eabc_usa_call
#define StartWirelessScanRequest main_0209ee6c_usa_call
#define WM_Disable main_0209eed0_usa_call
#define WM_PowerOn main_0209ef10_usa_call
#define WM_PowerOff main_0209ef50_usa_call
#define WMi_InitializeEx main_0209efb8_usa_call
#define WM_Reset main_0209f018_usa_call
#define WM_End main_0209f050_usa_call
#define WMi_StartParentEx main_0209f1bc_usa_call
#define WM_EndParent main_0209f228_usa_call
#define WM_EndScan main_0209f4a4_usa_call
#define WMi_SetCallbackTable target_0209e060
#define WMi_SendCommand target_0209e0d0
#define WMi_CheckStateEx target_0209e260
#define WMi_GetSystemWork target_0209e1ec
#define SetIrqDisableBit target_02094b80
#define WMi_CheckInitialized target_0209e1fc
#define LockCartridge target_02092b80
#define UnlockCartridge target_02092b9c
#define DisableIrq target_02094b6c
#define PXI_SendWordByFifo target_020971d4
#define CARDi_LockResource target_0209d184
#define CARDi_UnlockResource target_0209d208
#define WM_Init target_0209dde0
#define WMi_CheckIdle target_0209e218
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int LockCartridge();
extern int UnlockCartridge();
extern int DisableIrq();
extern int SetIrqDisableBit();
extern int PXI_SendWordByFifo();
extern int CARDi_LockResource();
extern int CARDi_UnlockResource();
extern int WM_Init();
extern int WMi_SetCallbackTable();
extern int WMi_SendCommand();
extern int WMi_GetSystemWork();
extern int WMi_CheckInitialized();
extern int WMi_CheckIdle();
extern int WMi_CheckStateEx();

u32 MIC_GetLastSamplingAddress(void)
{
    u32 v0 = *(volatile u32 *)0x27fff90u;
    return v0;
}

int  SendPxiCommandRetry(int a1)
{
  int result;

  do
    result = PXI_SendWordByFifo(8, a1, 0);
  while ( result != 0 );
  return result;
}

int  RTCi_ConvertTimeToSecond(u32 *a1)
{
  return a1[2] + 60 * (a1[1] + 60 * *a1);
}

u32 CARD_IsEnabled(void)
{
    u32 v0 = *(volatile u32 *)0x21d6740u;
    return v0;
}

void CARD_Enable(u32 arg0)
{
    *(volatile u32 *)0x21d6740u = arg0;
}

int  LockAndSetup(int a1)
{
  CARDi_LockResource(a1, 1);
  return LockCartridge(a1);
}

int  UnlockAndTeardown(int a1)
{
  UnlockCartridge(a1);
  return CARDi_UnlockResource(a1, 1);
}

u32 GetCallbackAddress(void)
{
    return 0x209d838u;
}

u32 GetGlobal021d7020(void)
{
    u32 v0 = *(volatile u32 *)0x21d7020u;
    return v0;
}

int ClearSharedFlagBit0()
{
  int result;

  result = *(unsigned short *)0x27fff96u;
  if ( (result & 1) != 0 )
  {
    result &= ~1u;
    *(u16 *)0x27fff96u = result;
  }
  return result;
}

int  WM_SetIndCallback(int a1)
{
  int v2;
  int v3;

  v2 = DisableIrq();
  v3 = WMi_CheckInitialized();
  if ( v3 != 0 )
  {
    SetIrqDisableBit(v2);
    return v3;
  }
  else
  {
    *(u32 *)(WMi_GetSystemWork() + 200) = a1;
    SetIrqDisableBit(v2);
    return 0;
  }
}

int WM_GetAllowedChannel()
{
  if ( WMi_CheckInitialized() != 0 )
    return 0x8000;
  else
    return *(unsigned short *)0x27ffcfau;
}

int  StartWirelessScanRequest(int a1, int a2)
{
  int result;
  u32 *v5;

  result = WMi_CheckStateEx(1, 0);
  if ( result == 0 )
  {
    WMi_SetCallbackTable(3, a1);
    v5 = (u32 *)WMi_GetSystemWork();
    result = WMi_SendCommand(3, 4, *v5, v5[1], v5[4], a2);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WM_Disable(int a1)
{
  int result;

  result = WMi_CheckStateEx(1, 1);
  if ( result == 0 )
  {
    WMi_SetCallbackTable(4, a1);
    result = WMi_SendCommand(4, 0);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WM_PowerOn(int a1)
{
  int result;

  result = WMi_CheckStateEx(1, 1);
  if ( result == 0 )
  {
    WMi_SetCallbackTable(5, a1);
    result = WMi_SendCommand(5, 0);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WM_PowerOff(int a1)
{
  int result;

  result = WMi_CheckStateEx(1, 2);
  if ( result == 0 )
  {
    WMi_SetCallbackTable(6, a1);
    result = WMi_SendCommand(6, 0);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WMi_InitializeEx(int a1, int a2, int a3, int a4)
{
  int result;
  u32 *v7;

  result = WM_Init(a1, a3);
  if ( result == 0 )
  {
    WMi_SetCallbackTable(0, a2);
    v7 = (u32 *)WMi_GetSystemWork();
    result = WMi_SendCommand(0, 4, *v7, v7[1], v7[4], a4);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WM_Reset(int a1)
{
  int result;

  result = WMi_CheckIdle();
  if ( result == 0 )
  {
    WMi_SetCallbackTable(1, a1);
    result = WMi_SendCommand(1, 0);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WM_End(int a1)
{
  int result;

  result = WMi_CheckStateEx(1, 2);
  if ( result == 0 )
  {
    WMi_SetCallbackTable(2, a1);
    result = WMi_SendCommand(2, 0);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WMi_StartParentEx(int a1, int a2)
{
  int result;
  int v5;

  result = WMi_CheckStateEx(1, 2);
  if ( result == 0 )
  {
    v5 = WMi_GetSystemWork();
    *(u16 *)(v5 + 336) = 0;
    *(u32 *)(v5 + 332) = 0;
    WMi_SetCallbackTable(8, a1);
    result = WMi_SendCommand(8, 1, a2);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WM_EndParent(int a1)
{
  int result;

  result = WMi_CheckStateEx(1, 7);
  if ( result == 0 )
  {
    WMi_SetCallbackTable(9, a1);
    result = WMi_SendCommand(9, 0);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WM_EndScan(int a1)
{
  int result;

  result = WMi_CheckStateEx(1, 5);
  if ( result == 0 )
  {
    WMi_SetCallbackTable(11, a1);
    result = WMi_SendCommand(11, 0);
    if ( result == 0 )
      return 2;
  }
  return result;
}
