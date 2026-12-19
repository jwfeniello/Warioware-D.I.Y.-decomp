/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeIndexedTableOffset main_020a07dc_usa_call
#define SendRequestDefault main_020a080c_usa_call
#define SendWirelessCommand20 main_020a0834_usa_call
#define SendWirelessCommand29 main_020a0a2c_usa_call
#define WM_MeasureChannel main_020a0a8c_usa_call
#define SetWirelessCallbackLocked main_020a0b04_usa_call
#define ConfigureSoundChannelLocked main_020a0b2c_usa_call
#define MBi_CommParentSendMsg main_020a1788_usa_call
#define FlushAndSendBuffer main_020a2bc4_usa_call
#define SendCommandAndNotify main_020a4fbc_usa_call
#define SendNetCommandWithIrqDisabled main_020a5620_usa_call
#define CTRDGi_ChangeLatestAccessCycle main_020a5b00_usa_body
#define FinishAndRestoreInterrupts main_020a5bd8_usa_call
#define SetDataPermissionMode main_020a5c4c_usa_call
#define WakeThreadAndUpdateIrqState main_020a5fec_usa_call
#define PopCount main_020a617c_usa_body
#define ComputeCrc32 main_020a6388_usa_call
#define PutCharToBoundedBuffer main_020a6f78_usa_body
#define Abs_020a7c48 main_020a7c48_usa_body
#define Abs_020a7c54 main_020a7c54_usa_call
#define DoNothing_020a7c60 main_020a7c60_usa_call
#define DoNothing_020a7c64 main_020a7c64_usa_call
#define ResetBitStreamState main_020a7c68_usa_body
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
#define WMi_SetCallbackTable target_0209e060
#define WMi_SendCommand target_0209e0d0
#define WMi_CheckIdle target_0209e218
#define CTRDGi_InitTaskInfo target_020a6078
#define CallLockCardBusWithCallback target_02092b24
#define OS_CreateThread target_02093140
#define OS_WakeupThreadDirect target_020934dc
#define DC_StoreRange target_02093e0c
#define DC_FlushRange target_02093e28
#define DC_WaitWriteBufferEmpty target_02093e4c
#define SetDataPermissions target_02094310
#define MemCopyAsm target_020956d8
#define WMi_SendCommandDirect target_0209e17c
#define WMi_GetSystemWork target_0209e1ec
#define WMi_CheckStateEx target_0209e260
#define WM_SetMPDataToPortEx target_0209f914
#define WM_StartDataSharing target_0209fc8c
#define IsValidChannel target_020a1eac
#define MBi_SendMP target_020a5008
#define MBi_CheckWmErrcode target_020a5190
#define MBi_IsTaskAvailable target_020a5474
#define MBi_SetTask target_020a54bc
#define MBi_MakeParentSendBuffer target_020a56fc
#define IsReadyAndNotBusy target_020a59b4
#define Crc32UpdateTable target_020a62fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int CallLockCardBusWithCallback();
extern int OS_CreateThread();
extern int OS_WakeupThreadDirect();
extern int DC_StoreRange();
extern int DC_FlushRange();
extern int DC_WaitWriteBufferEmpty();
extern int SetDataPermissions();
extern int DisableIrq();
extern int SetIrqDisableBit();
extern int MemCopyAsm();
extern int WMi_SetCallbackTable();
extern int WMi_SendCommand();
extern int WMi_SendCommandDirect();
extern int WMi_GetSystemWork();
extern int WMi_CheckIdle();
extern int WMi_CheckStateEx();
extern int WM_SetMPDataToPortEx();
extern int WM_StartDataSharing();
extern int IsValidChannel();
extern int target_020a2bc4();
extern int MBi_SendMP();
extern int MBi_CheckWmErrcode();
extern int MBi_IsTaskAvailable();
extern int MBi_SetTask();
extern int MBi_MakeParentSendBuffer();
extern int IsReadyAndNotBusy();
extern int CTRDGi_InitTaskInfo();
extern int target_020a617c();
extern int Crc32UpdateTable();

int  ComputeIndexedTableOffset(int a1, int a2, int a3, char a4)
{
  return a3 + *(unsigned short *)(a1 + 2064) * target_020a617c(a2 & ((1 << a4) - 1));
}

int  SendRequestDefault(int a1, unsigned int a2)
{
  return WM_StartDataSharing(a1, a2, 0xFFFF, 2, 1);
}

int  SendWirelessCommand20(int a1, unsigned int a2, int a3)
{
  int result;

  result = WMi_CheckIdle();
  if ( result == 0 )
  {
    if ( a2 > 3 )
      return 6;
    if ( a2 != 0 )
    {
      if ( a3 == 0 )
        return 6;
      DC_StoreRange(a3, 80);
    }
    WMi_SetCallbackTable(20, a1);
    result = WMi_SendCommand(20, 2, a2, a3);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  SendWirelessCommand29(int a1, int a2, int a3, int a4, unsigned short a5)
{
  int result;

  result = WMi_CheckIdle();
  if ( result == 0 )
  {
    WMi_SetCallbackTable(29, a1);
    result = WMi_SendCommand(29, 4, a2, a3, a4, a5);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  WM_MeasureChannel(int a1, short a2, short a3, short a4, unsigned short a5)
{
  int result;
  u16 v10[6];

  WMi_GetSystemWork();
  result = WMi_CheckStateEx(1, 2);
  if ( result == 0 )
  {
    WMi_SetCallbackTable(30, a1);
    v10[0] = 30;
    v10[1] = a2;
    v10[2] = a3;
    v10[3] = a4;
    v10[4] = a5;
    result = WMi_SendCommandDirect((int)v10, 0xAu, a5, (u16 *)0x1E);
    if ( result == 0 )
      return 2;
  }
  return result;
}

int  SetWirelessCallbackLocked(int a1)
{
  int v2;

  v2 = DisableIrq();
  *(u32 *)(*(u32 *)0x21dd62cu + 5348) = a1;
  return SetIrqDisableBit(v2);
}

int  ConfigureSoundChannelLocked(int a1)
{
  int v2;

  v2 = DisableIrq();
  if ( *(u32 *)0x21dd62cu != 0 && IsValidChannel(a1) != 0 )
  {
    MemCopyAsm(*(u32 *)0x21dd62cu + 4928 + 22 * (a1 - 1), *(u32 *)0x21dd62cu + 6002, 0x16u);
    SetIrqDisableBit(v2);
    return *(u32 *)0x21dd62cu + 6002;
  }
  else
  {
    SetIrqDisableBit(v2);
    return 0;
  }
}

int  MBi_CommParentSendMsg(char a1, int a2)
{
  int v3;
  u8 v5[8];

  v3 = *(u32 *)0x21dd62cu;
  v5[0] = a1;
  MBi_MakeParentSendBuffer(v5, v3);
  return target_020a2bc4(6, a2, *(u32 *)0x21dd62cu);
}

int  FlushAndSendBuffer(int a1, int a2, int a3)
{
  DC_FlushRange(a3, (a1 + 31) & 0xFFFFFFE0);
  DC_WaitWriteBufferEmpty();
  return MBi_SendMP(a3, a1, a2);
}

int  SendCommandAndNotify(int a1, int a2, unsigned int a3, int a4, unsigned short a5)
{
  int v5;

  v5 = WM_SetMPDataToPortEx(a1, 0, a2, a3, a5, 1u, 3u);
  MBi_CheckWmErrcode(15, v5);
  return v5;
}

int  SendNetCommandWithIrqDisabled(int a1)
{
  int v2;

  v2 = DisableIrq();
  if ( MBi_IsTaskAvailable() )
    MBi_SetTask((u32 *)(*(u32 *)0x21dd660u + 196), 0, a1, 0);
  return SetIrqDisableBit(v2);
}

u32 CTRDGi_ChangeLatestAccessCycle(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u32 *)arg0 = ((s32)(v0 & 0xcu) >> 2);
    u32 v2 = *(volatile u16 *)0x4000204u;
    *(volatile u32 *)(arg0 + 4u) = ((s32)(v2 & 0x10u) >> 4);
    u32 v4 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = ((v4 & ~0xcu) | 0xcu);
    u32 v6 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v6 & ~0x10u);
    return (v6 & ~0x10u);
}

int  FinishAndRestoreInterrupts(int a1, u32 *a2)
{
  if ( *a2 == 0 )
    CallLockCardBusWithCallback(a1);
  return SetIrqDisableBit(a2[1]);
}

int  SetDataPermissionMode(int a1)
{
  int v2;
  int v3;

  v2 = DisableIrq();
  *(u32 *)0x21dd678u = a1;
  if ( !IsReadyAndNotBusy() )
  {
    if ( a1 != 0 )
      v3 = 4096;
    else
      v3 = 20480;
    SetDataPermissions(61440, v3);
  }
  return SetIrqDisableBit(v2);
}

int  WakeThreadAndUpdateIrqState(u32 *a1)
{
  int v2;

  v2 = DisableIrq();
  if ( *(u32 *)0x21dd848u == 0 )
  {
    *(u32 *)0x21dd848u = (int)a1;
    CTRDGi_InitTaskInfo(a1 + 49);
    CTRDGi_InitTaskInfo(0x21dd84cu);
    a1[48] = 0;
    OS_CreateThread(a1, (int)0x20a608cu, (int)a1, (int)0x21ddc70u, 1024, 20);
    OS_WakeupThreadDirect((int)a1);
  }
  return SetIrqDisableBit(v2);
}

u32 PopCount(u32 arg0)
{
    return ((((((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) + ((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) >> 4)) & 0xf0f0f0fu) + ((((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) + ((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) >> 4)) & 0xf0f0f0fu) >> 8)) + (((((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) + ((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) >> 4)) & 0xf0f0f0fu) + ((((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) + ((((arg0 - (0x55555555u & (arg0 >> 1))) & 0x33333333u) + (0x33333333u & ((arg0 - (0x55555555u & (arg0 >> 1))) >> 2))) >> 4)) & 0xf0f0f0fu) >> 8)) >> 16)) & 0xffu);
}

unsigned int  ComputeCrc32(int a1, char *a2, unsigned int a3)
{
  unsigned int v4;

  v4 = 0xFFFFFFFF;
  Crc32UpdateTable(a1, &v4, a2, a3);
  return ~v4;
}

int  PutCharToBoundedBuffer(int result, char a2)
{
  if ( *(u32 *)result != 0 )
  {
    **(u8 **)(result + 4) = a2;
    --*(u32 *)result;
  }
  ++*(u32 *)(result + 4);
  return result;
}

int  Abs_020a7c48(int result)
{
  if ( result < 0 )
    return -result;
  return result;
}

int  Abs_020a7c54(int result)
{
  if ( result < 0 )
    return -result;
  return result;
}

void DoNothing_020a7c60(void)
{
}

void DoNothing_020a7c64(void)
{
}

u32 * ResetBitStreamState(u32 *result)
{
  int v1;

  result[9] = result[7];
  v1 = result[8];
  result[10] = v1;
  result[10] = v1 - (result[6] & result[11]);
  result[13] = result[6];
  return result;
}
