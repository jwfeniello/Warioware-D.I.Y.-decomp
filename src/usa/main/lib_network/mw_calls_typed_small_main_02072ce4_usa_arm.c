/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SBServerGetPing main_02073f70_usa
#define gsifree target_0205122c
#define SBReleaseStr target_0207458c
#define TableFree target_0204fc98
#define current_time target_02050664
#define SBEngineCleanup target_020730b0
#define ServerBrowserBeginUpdate2 target_02074090
#define SBServerListCleanup target_02074e7c
#define SBListThink target_0207648c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int TableFree();
extern int current_time();
extern int gsifree();
extern int target_02072d18();
extern int SBEngineCleanup();
extern int target_020735a4();
extern int ServerBrowserBeginUpdate2();
extern int SBReleaseStr();
extern int SBServerListCleanup();
extern int SBListThink();

u32 * main_02072ce4_usa_body(u32 *result, int a2)
{
  int v2;

  v2 = result[1];
  if ( v2 != 0 )
    *(u32 *)(v2 + 36) = a2;
  result[1] = a2;
  *(u32 *)(a2 + 36) = 0;
  if ( *result == 0 )
    *result = a2;
  ++result[2];
  return result;
}

int  main_02072d18_usa_body(int *a1)
{
  int v1;
  int v2;

  v1 = *a1;
  if ( *a1 != 0 )
  {
    v2 = *(u32 *)(v1 + 36);
    *a1 = v2;
    if ( v2 == 0 )
      a1[1] = 0;
    --a1[2];
  }
  return v1;
}

void main_02072db8_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
}

u32 main_02073338_usa_call(void)
{
    return 1u;
}

unsigned int  main_020734d4_usa_call(int a1)
{
  unsigned int result;
  int v3;
  unsigned int v4;
  int v5;

  result = current_time(a1);
  v3 = *(u32 *)(a1 + 8);
  v4 = result;
  if ( v3 != 0 )
  {
    v5 = 0x9c4u;
    do
    {
      result = *(u32 *)(v3 + 28) + 2500;
      if ( v4 <= result )
        break;
      *(u8 *)(v3 + 21) |= 0x10u;
      *(u32 *)(*(u32 *)(a1 + 8) + 28) = v5;
      *(u8 *)(*(u32 *)(a1 + 8) + 21) &= 0xD3u;
      (*(void ( **)(int, int, u32, u32))(a1 + 68))(
        a1,
        1,
        *(u32 *)(a1 + 8),
        *(u32 *)(a1 + 72));
      result = target_02072d18((int *)(a1 + 8));
      v3 = *(u32 *)(a1 + 8);
    }
    while ( v3 != 0 );
  }
  return result;
}

int  main_02073604_usa_body(int result, char a2)
{
  int v2;

  v2 = *(u32 *)(result + 64);
  if ( v2 < 20 )
  {
    *(u32 *)(result + 64) = v2 + 1;
    result += v2;
    *(u8 *)(result + 44) = a2;
  }
  return result;
}

int  main_020736fc_usa_call(int *a1)
{
  int v1;

  v1 = *a1;
  TableFree(*(u32 *)(*a1 + 24));
  *(u32 *)(v1 + 24) = 0;
  return gsifree(v1);
}

u32 main_020738a0_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return v0;
}

u32 main_020738a8_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 4u);
    return ((((((s32)v0 >> 8) & 0xffu) | ((v0 << 8) & 0xff00u)) << 16) >> 16);
}

u32 main_020738cc_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 4u);
    return v0;
}

u32 main_020738ec_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 8u);
    return v0;
}

u32 main_020738f4_usa_body(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 0xcu);
    return ((((((s32)v0 >> 8) & 0xffu) | ((v0 << 8) & 0xff00u)) << 16) >> 16);
}

void main_02073918_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x24u) = arg1;
}

u32 main_02073920_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x24u);
    return v0;
}

int  main_02073f18_usa_call(u32 *a1)
{
  SBReleaseStr(0, *a1);
  return SBReleaseStr(0, a1[1]);
}

u32 SBServerGetPing(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x1cu);
    return v0;
}

void main_02074024_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0x15u) = arg1;
}

void main_0207402c_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg0 + 8u) = arg1;
    *(volatile u16 *)(arg0 + 0xcu) = arg2;
}

void main_02074038_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x10u) = arg1;
}

void main_02074040_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0x14u) = arg1;
}

u32 main_02074048_usa(u32 arg0)
{
    u32 v0 = *(volatile u8 *)(arg0 + 0x14u);
    return v0;
}

int  main_0207406c_usa_call(u32 *a1)
{
  SBServerListCleanup(a1 + 19);
  SBEngineCleanup(a1);
  return gsifree((int)a1);
}

int  main_020741c0_usa_call(int *a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  return ServerBrowserBeginUpdate2(a1, a2, a3, a4, a5, a6, 128, a7);
}

int  main_02074294_usa_call(u32 *a1)
{
  target_020735a4(a1);
  return SBListThink(a1 + 19);
}
