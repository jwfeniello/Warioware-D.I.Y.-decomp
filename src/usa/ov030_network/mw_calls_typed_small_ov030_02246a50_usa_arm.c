/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsCoreThink target_02051894
#define SetDownloadAttribute target_02248dc4
#define gsCoreIsShutdown target_020519b0
#define SOC_Close target_0207a810
#define ClearQuad_02093bcc target_02093bcc
#define gsCoreShutdown target_0205193c
#define CPS_SslAddRandomSeed target_02081fa8
#define OS_Sleep target_020936b0
#define OS_GetLowEntropyData target_02094df0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int gsCoreThink();
extern int gsCoreShutdown();
extern int gsCoreIsShutdown();
extern int target_0207a6a8();
extern int target_0207a75c();
extern int SOC_Close();
extern int CPS_SslAddRandomSeed();
extern int OS_Sleep();
extern int ClearQuad_02093bcc();
extern int OS_GetLowEntropyData();
extern int target_022227b4();
extern int target_02246a50();
extern int target_02246acc();
extern int target_02248d80();
extern int SetDownloadAttribute();
extern int target_0224a5cc();
extern int target_0224a5e0();
extern int target_0224a668();

int  ov030_02246a50_usa_call(int a1)
{
  ((void ( *)(u32))*(u32 *)0x2255858u)(*(u32 *)(a1 + 48));
  return target_02246acc(a1);
}

unsigned int  ov030_02246fe4_usa_call(unsigned int result)
{
  if ( (result & 0x8000) != 0 )
    result &= ~0x8000u;
  return result;
}

int ov030_02246ff0_usa_call()
{
  OS_GetLowEntropyData(0x225622cu);
  return CPS_SslAddRandomSeed(0x225622cu, 32);
}

int  ov030_022470a0_usa_call(int a1, int a2)
{
  int result;

  for ( result = SOC_Close(a2); result == -26; result = SOC_Close(a2) )
    OS_Sleep(500);
  return result;
}

int  ov030_02247158_usa_call(int a1, int a2, int a3, int a4, int a5)
{
  int result;

  result = target_0207a6a8(a2, a3, a4, a5);
  if ( result < 0 )
  {
    if ( *(u32 *)(a1 + 4) != 0 )
    {
      return 0xfffffc16u;
    }
    else if ( result == -56 )
    {
      return 0;
    }
    else
    {
      return -1001;
    }
  }
  return result;
}

int  ov030_022471a4_usa_call(int a1, int a2, int a3, int a4, int a5)
{
  int result;

  result = target_0207a75c(a2, a3, a4, a5);
  if ( result < 0 )
  {
    if ( *(u32 *)(a1 + 4) != 0 )
    {
      return 0xfffffc16u;
    }
    else if ( result == -56 )
    {
      return 0;
    }
    else
    {
      return -1001;
    }
  }
  return result;
}

int  ov030_02248e94_usa_call(u8 *a1, u8 *a2, u8 *a3)
{
  int v6;
  int v8;

  target_0224a5cc();
  target_02248d80();
  if ( SetDownloadAttribute(0, a1) != 0
    && SetDownloadAttribute(1, a2) != 0
    && (v6 = SetDownloadAttribute(2, a3)) != 0 )
  {
    target_0224a5e0(v6);
    return 1;
  }
  else
  {
    v8 = target_02248d80();
    target_0224a5e0(v8);
    return 0;
  }
}

int  ov030_02248f4c_usa_body(unsigned int a1)
{
  if ( a1 >= 0x41 && a1 <= 0x5A )
    return a1 - 65;
  if ( a1 >= 0x61 && a1 <= 0x7A )
    return a1 - 71;
  if ( a1 >= 0x30 && a1 <= 0x39 )
    return a1 + 4;
  if ( a1 == 46 )
    return 62;
  if ( a1 == 45 )
    return 63;
  return -1;
}

u32 ov030_02248fa4_usa(u32 arg0)
{
    return (((s32)arg0 >> 2) + (((s32)arg0 >> 2) << 1));
}

int  ov030_02249968_usa_call(int a1, int a2)
{
  int v3;

  v3 = target_02246a50(a2);
  target_0224a668(v3);
  return ((int ( *)(int))*(u32 *)0x22566b4u)(a1);
}

int ov030_0224a5b0_usa_call()
{
  ClearQuad_02093bcc(0x2256898u);
  return 1;
}

void ov030_0224a5c8_usa_call(void)
{
}

int ov030_0224a5f4_usa_call()
{
  ClearQuad_02093bcc(0x2256880u);
  *(u32 *)0x225687cu = 0;
  return 1;
}

void ov030_0224a61c_usa_call(void)
{
}

int ov030_0224a9f4_usa_call()
{
  if ( gsCoreIsShutdown() != 2 )
    gsCoreThink(0);
  return target_022227b4();
}

int ov030_0224b220_usa_call()
{
  int v0;
  int result;

  gsCoreShutdown();
  v0 = gsCoreThink(0);
  result = gsCoreIsShutdown(v0);
  if ( result != 2 )
    return gsCoreThink(0);
  return result;
}

int  ov030_0224b778_usa_body(int a1, u32 *a2)
{
  int result;

  switch ( a1 )
  {
    case 0:
      *a2 = 0;
      result = 0;
      break;
    case 1:
      *a2 = 8;
      result = 2;
      break;
    case 2:
      *a2 = 8;
      result = 3;
      break;
    case 3:
      *a2 = 9;
      result = 1;
      break;
    default:
      result = 17;
      break;
  }
  return result;
}

int  ov030_0224b7d8_usa_body(int a1, u32 *a2)
{
  int result;

  *a2 = 20;
  switch ( a1 )
  {
    case 0:
      *a2 = 0;
      result = 0;
      break;
    case 1:
      result = 5;
      break;
    case 2:
      *a2 = 9;
      result = 1;
      break;
    case 3:
      result = 6;
      break;
    case 4:
      result = 7;
      break;
    case 5:
      result = 8;
      break;
    case 6:
      result = 9;
      break;
    case 7:
      result = 10;
      break;
    case 8:
      result = 11;
      break;
    case 9:
      result = 12;
      break;
    case 10:
      result = 13;
      break;
    case 11:
      result = 14;
      break;
    case 12:
      result = 15;
      break;
    case 13:
      result = 16;
      break;
    case 14:
      result = 17;
      break;
    default:
      result = 17;
      break;
  }
  return result;
}

int  ov030_0224b8b4_usa_call(int a1, int a2)
{
  return 0xffff63c0u - (a2 + 100 * a1);
}

int  ov030_0224bab4_usa_body(int a1, u32 *a2)
{
  int result;

  *a2 = 20;
  switch ( a1 )
  {
    case 0:
      *a2 = 0;
      result = 1;
      break;
    case 1:
      result = 23;
      break;
    case 2:
      result = 24;
      break;
    case 3:
      result = 25;
      break;
    case 4:
      result = 26;
      break;
    case 5:
      result = 27;
      break;
    case 6:
      result = 31;
      break;
    case 7:
      result = 28;
      break;
    default:
      result = 28;
      break;
  }
  return result;
}

int  ov030_0224bb38_usa_call(int a1, int a2)
{
  return 0xffff63c0u - (a2 + 100 * a1 + 50);
}
