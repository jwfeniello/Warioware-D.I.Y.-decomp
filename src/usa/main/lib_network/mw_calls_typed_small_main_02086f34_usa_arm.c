/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WCMi_CpsifSendNullPacket main_02087150_usa_call
#define NNS_FndInitList main_02087690_usa
#define WcmCpsifTryLockMutexInIRQ target_02087460
#define WCMi_CpsifUnlockMutexInIRQ target_020874b0
#define WcmGetLinkLevel target_020875d8
#define NNSi_FndInitHeapHead target_020878f8
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define WM_SetDCFData target_0209fb54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_0208578c();
extern int WcmCpsifTryLockMutexInIRQ();
extern int WCMi_CpsifUnlockMutexInIRQ();
extern int target_020874e8();
extern int WcmGetLinkLevel();
extern int target_020876a8();
extern int NNSi_FndInitHeapHead();
extern int DisableIrq();
extern int SetIrqDisableBit();
extern int WM_SetDCFData();

int main_02086f34_usa_call()
{
  int v0;
  int v1;

  v0 = target_0208578c() + 0x2000;
  v1 = *(u32 *)(v0 + 624);
  if ( v1 != 0 && *(u32 *)(v0 + 628) > 0xCu )
    return *(u32 *)(v1 + 4);
  else
    return 0;
}

int  main_02086f64_usa_call(int a1)
{
  int v2;
  int i;
  int v4;

  v2 = target_0208578c() + 0x2000;
  i = 0;
  v4 = *(u32 *)(v2 + 624);
  if ( a1 == 0 )
    return 0;
  if ( v4 != 0 && *(u32 *)(v2 + 628) > 0xCu )
  {
    for ( i = *(u32 *)(v4 + 4); i != 0; i = *(u32 *)(i + 12) )
    {
      if ( target_020874e8(i + 20, a1) != 0 )
        break;
    }
  }
  return i;
}

int WCMi_CpsifSendNullPacket()
{
  int result;
  int v1;

  result = target_0208578c();
  v1 = result;
  if ( result != 0 )
  {
    result += 0x2000;
    if ( *(u32 *)(v1 + 8800) == 9 )
    {
      result = *(unsigned char *)(v1 + 8811);
      if ( result != 1 )
      {
        result = WcmCpsifTryLockMutexInIRQ(0x21cf51cu);
        if ( result != 0 )
        {
          result = WM_SetDCFData(0x208744cu, v1 + 8516, v1 + 3840, 0);
          if ( result != 2 )
            return WCMi_CpsifUnlockMutexInIRQ(0x21cf51cu);
        }
      }
    }
  }
  return result;
}

int  main_020874e8_usa_body(int a1, int a2)
{
  int i;

  for ( i = 0; i < 6; ++i )
  {
    if ( *(unsigned char *)(a1 + i) != *(unsigned char *)(a2 + i) )
      return 0;
  }
  return 1;
}

int  main_02087514_usa_call(int a1)
{
  int v1;
  int v2;
  int v3;

  v1 = DisableIrq(a1);
  v2 = target_0208578c();
  v3 = 0;
  if ( v2 != 0 && *(u32 *)(v2 + 8800) == 9 )
    v3 = WcmGetLinkLevel();
  SetIrqDisableBit(v1);
  return v3;
}

void NNS_FndInitList(u32 arg0, u32 arg1)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u16 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0xau) = arg1;
}

int  main_020876a8_usa_body(int result, int a2)
{
  u32 *v2;

  v2 = (u32 *)(a2 + *(unsigned short *)(result + 10));
  v2[1] = 0;
  *v2 = 0;
  *(u32 *)result = a2;
  *(u32 *)(result + 4) = a2;
  ++*(u16 *)(result + 8);
  return result;
}

int  main_020876d4_usa_call(int result, int a2)
{
  int v2;

  if ( *(u32 *)result == 0 )
    return target_020876a8(result, a2);
  v2 = *(unsigned short *)(result + 10);
  *(u32 *)(a2 + v2) = *(u32 *)(result + 4);
  *(u32 *)(a2 + v2 + 4) = 0;
  *(u32 *)(*(u32 *)(result + 4) + *(unsigned short *)(result + 10) + 4) = a2;
  *(u32 *)(result + 4) = a2;
  ++*(u16 *)(result + 8);
  return result;
}

int  main_02087728_usa_call(int result, int a2)
{
  int v2;

  if ( *(u32 *)result == 0 )
    return target_020876a8(result, a2);
  v2 = *(unsigned short *)(result + 10);
  *(u32 *)(a2 + v2) = 0;
  *(u32 *)(a2 + v2 + 4) = *(u32 *)result;
  *(u32 *)(*(u32 *)result + *(unsigned short *)(result + 10)) = a2;
  *(u32 *)result = a2;
  ++*(u16 *)(result + 8);
  return result;
}

int  main_020879b8_usa_body(u32 *a1, int a2)
{
  int v2;
  int v3;

  v2 = *(u32 *)(a2 + 8);
  v3 = *(u32 *)(a2 + 12);
  if ( v2 != 0 )
    *(u32 *)(v2 + 12) = v3;
  else
    *a1 = v3;
  if ( v3 != 0 )
    *(u32 *)(v3 + 8) = v2;
  else
    a1[1] = v2;
  return v2;
}

int  main_020879e0_usa_body(int *a1, int a2, int a3)
{
  int v3;

  *(u32 *)(a2 + 8) = a3;
  if ( a3 != 0 )
  {
    v3 = *(u32 *)(a3 + 12);
    *(u32 *)(a3 + 12) = a2;
  }
  else
  {
    v3 = *a1;
    *a1 = a2;
  }
  *(u32 *)(a2 + 12) = v3;
  if ( v3 != 0 )
    *(u32 *)(v3 + 8) = a2;
  else
    a1[1] = a2;
  return a2;
}

int  main_02087a10_usa_body(int *a1, short a2)
{
  int v2;

  v2 = *a1;
  *(u16 *)v2 = a2;
  *(u16 *)(v2 + 2) = 0;
  *(u32 *)(v2 + 4) = a1[1] - (v2 + 16);
  *(u32 *)(v2 + 8) = 0;
  *(u32 *)(v2 + 12) = 0;
  return v2;
}

u32 * main_02087f5c_usa_call(u32 *a1, int a2, unsigned char a3)
{
  NNSi_FndInitHeapHead(a1, 0x46524d48u, (int)(a1 + 12), a2, a3);
  a1[9] = a1[6];
  a1[10] = a1[7];
  a1[11] = 0;
  return a1;
}
