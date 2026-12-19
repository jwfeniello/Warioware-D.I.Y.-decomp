/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define G2S_GetBG0ScrPtr main_02090f70_usa_body
#define G2S_GetBG1ScrPtr main_02090fc4_usa_body
#define G2S_GetBG0CharPtr main_02091208_usa_body
#define G2S_GetBG1CharPtr main_0209125c_usa_body
#define BuildWindowControl main_020913d4_usa_body
#define DoNothing_02092528 main_02092528_usa_call
#define SetIrqEnableMask main_020927f0_usa_body
#define EnableIrqMask main_0209281c_usa_body
#define DisableIrqMask main_0209284c_usa_body
#define SetIrqFlags main_0209287c_usa_body
#define ClearExmemcntBit7 main_02092b50_usa_body
#define SetExmemcntBit7 main_02092b68_usa_body
#define ClearExmemcntBit11 main_02092bd4_usa_body
#define SetExmemcntBit11 main_02092bec_usa_body
#define GetHalfword04 main_02092c04_usa_call
#define PopQueueHead main_02092dc0_usa_body
#define PopThreadQueueHead main_02092e48_usa_body
#define OS_IsThreadAvailable main_02093130_usa
#define ReleaseMemberB0 main_020933c8_usa_call
#define WakeThreadIfNotDone main_020933e0_usa_call
#define OS_WakeupThreadDirect main_020934dc_usa_call
#define OS_RescheduleThread main_0209352c_usa_call
#define OS_GetThreadPriority main_020936a8_usa
#define SetFieldB4 main_02093818_usa
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define OSi_RescheduleThread target_02092f20
#define OS_SleepThread target_02093424
#define OS_CancelAlarm target_02094988
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OSi_RescheduleThread();
extern int OS_SleepThread();
extern int OS_CancelAlarm();
extern int DisableIrq();
extern int SetIrqDisableBit();

u32 G2S_GetBG0ScrPtr(void)
{
    u32 v0 = *(volatile u16 *)0x4001008u;
    return ((((s32)(v0 & 0x1f00u) >> 8) << 11) + 0x6200000u);
}

u32 G2S_GetBG1ScrPtr(void)
{
    u32 v0 = *(volatile u16 *)0x400100au;
    return ((((s32)(v0 & 0x1f00u) >> 8) << 11) + 0x6200000u);
}

u32 G2S_GetBG0CharPtr(void)
{
    u32 v0 = *(volatile u16 *)0x4001008u;
    return ((((s32)(v0 & 0x3cu) >> 2) << 14) + 0x6200000u);
}

u32 G2S_GetBG1CharPtr(void)
{
    u32 v0 = *(volatile u16 *)0x400100au;
    return ((((s32)(v0 & 0x3cu) >> 2) << 14) + 0x6200000u);
}

int * BuildWindowControl(int *result, int a2, int a3, int a4, int a5)
{
  *result = a2 | 0x40 | (a3 << 8) | ((a4 | (a5 << 8)) << 16);
  return result;
}

void DoNothing_02092528(void)
{
}

u32 SetIrqEnableMask(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    u32 v2 = *(volatile u32 *)(0x4000208u + 8u);
    *(volatile u32 *)(0x4000208u + 8u) = arg0;
    u32 v4 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = v0;
    return v2;
}

u32 EnableIrqMask(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    u32 v2 = *(volatile u32 *)(0x4000208u + 8u);
    *(volatile u32 *)(0x4000208u + 8u) = (v2 | arg0);
    u32 v4 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = v0;
    return v2;
}

u32 DisableIrqMask(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    u32 v2 = *(volatile u32 *)(0x4000208u + 8u);
    *(volatile u32 *)(0x4000208u + 8u) = (v2 & (~arg0));
    u32 v4 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = v0;
    return v2;
}

u32 SetIrqFlags(u32 arg0)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    u32 v2 = *(volatile u32 *)(0x4000208u + 0xcu);
    *(volatile u32 *)(0x4000208u + 0xcu) = arg0;
    u32 v4 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = v0;
    return v2;
}

u32 ClearExmemcntBit7(void)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v0 & ~0x80u);
    return (v0 & ~0x80u);
}

u32 SetExmemcntBit7(void)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v0 | 0x80u);
    return (v0 | 0x80u);
}

u32 ClearExmemcntBit11(void)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v0 & ~0x800u);
    return (v0 & ~0x800u);
}

u32 SetExmemcntBit11(void)
{
    u32 v0 = *(volatile u16 *)0x4000204u;
    *(volatile u16 *)0x4000204u = (v0 | 0x800u);
    return (v0 | 0x800u);
}

u32 GetHalfword04(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 4u);
    return v0;
}

int  PopQueueHead(int *a1)
{
  int v1;
  int v2;

  v1 = *a1;
  if ( *a1 != 0 )
  {
    v2 = *(u32 *)(v1 + 128);
    *a1 = v2;
    if ( v2 != 0 )
    {
      *(u32 *)(v2 + 124) = 0;
    }
    else
    {
      a1[1] = 0;
      *(u32 *)(v1 + 120) = 0;
    }
  }
  return v1;
}

int  PopThreadQueueHead(int *a1)
{
  int v1;
  int v2;

  v1 = *a1;
  if ( *a1 != 0 )
  {
    v2 = *(u32 *)(v1 + 16);
    *a1 = v2;
    if ( v2 != 0 )
      *(u32 *)(v2 + 20) = 0;
    else
      a1[1] = 0;
  }
  return v1;
}

u32 OS_IsThreadAvailable(void)
{
    u32 v0 = *(volatile u32 *)0x21d4668u;
    return v0;
}

int  ReleaseMemberB0(int a1)
{
  int result;

  result = *(u32 *)(a1 + 176);
  if ( result != 0 )
    return OS_CancelAlarm(result);
  return result;
}

int  WakeThreadIfNotDone(int a1)
{
  int v2;

  v2 = DisableIrq(a1);
  if ( *(u32 *)(a1 + 100) != 2 )
    OS_SleepThread(a1 + 156);
  return SetIrqDisableBit(v2);
}

int  OS_WakeupThreadDirect(int a1)
{
  int v2;

  v2 = DisableIrq(a1);
  *(u32 *)(a1 + 100) = 1;
  OSi_RescheduleThread();
  return SetIrqDisableBit(v2);
}

int  OS_RescheduleThread(int a1)
{
  int v1;

  v1 = DisableIrq(a1);
  OSi_RescheduleThread();
  return SetIrqDisableBit(v1);
}

u32 OS_GetThreadPriority(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x70u);
    return v0;
}

void SetFieldB4(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0xb4u) = arg1;
}
