/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Abort ov030_02211430_usa_call
#define DWCi_Http_InitCpsSocket ov030_02211504_usa_call
#define DWCi_Http_CPSCallback ov030_02211d58_usa_body
#define DWC_Free ov030_02215c0c_usa_call
#define DWCi_IsError target_02215b50
#define Strlen_020ab40c target_020ab40c
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define MI_CpuFill8 target_0209561c
#define OS_SNPrintf target_02092cfc
#define OS_CreateThread target_02093140
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define OS_WakeupThreadDirect target_020934dc
#define strcpy target_020ab428
#define strchr target_020ab6b8
#define DWC_Http_GetResult target_022123ec
#define SvlProcess target_02213d40
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_0207df38();
extern int OS_SNPrintf();
extern int OS_CreateThread();
extern int WakeThreadIfNotDone();
extern int OS_IsThreadTerminated();
extern int OS_WakeupThreadDirect();
extern int OS_LockMutex();
extern int OS_UnlockMutex();
extern int MI_CpuFill8();
extern int Strlen_020ab40c();
extern int strcpy();
extern int strchr();
extern int DWC_Http_GetResult();
extern int target_02213a8c();
extern int SvlProcess();
extern int DWCi_IsError();
extern int target_02215b84();
extern int target_02216ca8();
extern int target_02248e94();
extern int target_0224944c();
extern int target_02249d9c();
extern int target_02249e18();
extern int target_0224a0dc();
extern int target_0224a2a0();

int  DWC_Http_Abort(int a1)
{
  int result;

  result = *(unsigned char *)(a1 + 4096);
  if ( result == 255 )
  {
    OS_LockMutex(a1 + 7160);
    *(u32 *)(a1 + 7184) = 1;
    OS_UnlockMutex(a1 + 7160);
    result = *(u32 *)(a1 + 7076);
    if ( result != 0 )
      return WakeThreadIfNotDone(a1 + 6968);
  }
  return result;
}

int  DWCi_Http_InitCpsSocket(u32 *a1)
{
  int v2;

  MI_CpuFill8(a1 + 1102, 0, 100);
  a1[1117] = 0xb68u;
  v2 = 0x5eau;
  a1[1118] = a1[1651];
  a1[1120] = v2;
  a1[1121] = a1[1652];
  return target_0207df38(a1 + 1102);
}

unsigned int  DWCi_Http_CPSCallback(unsigned int result)
{
  if ( (result & 0x8000) != 0 )
    result &= ~0x8000u;
  return result;
}

int  ov030_02212498_usa_call(int a1, int a2, int a3, int a4)
{
  int v6;

  v6 = DWC_Http_GetResult(a1, a2);
  if ( v6 == 0 )
    return 0;
  if ( Strlen_020ab40c() >= a4 )
    return 0;
  strcpy(a3, v6);
  return 1;
}

int ov030_022127a0_usa_call()
{
  int v0;

  OS_LockMutex(*(u32 *)0x2252768u + 4572);
  v0 = *(u32 *)(*(u32 *)0x2252768u + 4096);
  OS_UnlockMutex(*(u32 *)0x2252768u + 4572);
  return v0;
}

u32 ov030_022127e0_usa_body(void)
{
    u32 v0 = *(volatile u32 *)0x2252768u;
    u32 v1 = *(volatile u32 *)((v0 + 0x1000u) + 4u);
    return v1;
}

int ov030_022127f8_usa_call()
{
  int result;

  if ( *(u32 *)(*(u32 *)0x2252768u + 4488) == 0
    || (result = OS_IsThreadTerminated(*(u32 *)0x2252768u + 4380)) != 0 )
  {
    OS_CreateThread(
      *(u32 *)0x2252768u + 4380,
      0x2212880u,
      *(u32 *)0x2252768u,
      *(u32 *)0x2252768u + 4096,
      4096,
      16);
    return OS_WakeupThreadDirect(*(u32 *)0x2252768u + 4380);
  }
  return result;
}

int  ov030_02214744_usa_body(int a1)
{
  int i;

  for ( i = 0; i < 32; ++i )
  {
    if ( *(u8 *)(a1 + i) != 0 )
      return 1;
  }
  return 0;
}

u32 ov030_02214f1c_usa(void)
{
    return 0x2252808u;
}

u32 ov030_02215b84_usa(u32 arg0)
{
    return (arg0 - 0x20u);
}

u32 ov030_02215b8c_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)arg0 = 0x4457434du;
    *(volatile u32 *)(arg0 + 4u) = arg1;
    return (arg0 + 0x20u);
}

int  ov030_02215ba4_usa_call(int a1)
{
  return *(u32 *)(target_02215b84(a1) + 4);
}

int  DWC_Free(int result, int a2)
{
  int v2;
  int v3;

  v2 = result;
  if ( a2 != 0 )
  {
    v3 = target_02215b84(a2);
    return ((int ( *)(int, int, int))*(u32 *)0x2252848u)(v2, v3, *(u32 *)(v3 + 4) + 32);
  }
  return result;
}

int ov030_022166dc_usa_call()
{
  int v0;

  v0 = SvlProcess();
  if ( (unsigned int)(v0 - 3) <= 2 )
    target_02213a8c();
  return v0;
}

int  ov030_02216b88_usa_call(int a1, int a2, int a3)
{
  if ( DWCi_IsError() )
    return 0;
  else
    return target_02248e94(a1, a2, a3);
}

int  ov030_02216bbc_usa_call(int a1)
{
  if ( DWCi_IsError() )
    return 0;
  else
    return target_02249d9c(a1);
}

int  ov030_02216be0_usa_call(int a1, int a2, int a3)
{
  if ( DWCi_IsError() )
    return 0;
  MI_CpuFill8(a1, 0, 176 * a3);
  return target_02249e18(a1, a2, a3);
}

int  ov030_02216c28_usa_call(int a1, int a2, int a3)
{
  if ( DWCi_IsError() )
    return 0;
  else
    return target_0224a0dc(a1, a2, a3, 0);
}

int ov030_02216c60_usa_call()
{
  if ( DWCi_IsError() )
    return 0;
  else
    return target_0224944c();
}

int  ov030_02216c7c_usa_call(int a1, int a2)
{
  if ( DWCi_IsError() )
    return 0;
  else
    return target_0224a2a0(a1, a2);
}

int  ov030_02216ca8_usa_call(int a1, int a2, int a3, int a4)
{
  OS_SNPrintf(a3, 4096, 0x2250814u, a4, a1, a4, a2);
  return Strlen_020ab40c(a3);
}

int  ov030_02216ce0_usa_call(int a1, int a2, int a3, int a4)
{
  int v8;

  v8 = strchr(a3, 0);
  target_02216ca8(a1, a2, v8, a4);
  return Strlen_020ab40c(a3);
}

int  ov030_02216f3c_usa_body(u16 *a1)
{
  int v1;

  v1 = 0;
  if ( *a1 != 0 )
  {
    do
      ++v1;
    while ( a1[v1] != 0 );
  }
  return v1;
}

int ov030_022177f4_usa_call()
{
  if ( *(u32 *)0x2252874u != 0 )
    return *(unsigned char *)(*(u32 *)0x2252874u + 44);
  else
    return 0;
}
