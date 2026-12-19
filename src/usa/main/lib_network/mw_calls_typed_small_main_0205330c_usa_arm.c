/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsiSoapTaskThink main_02053980_usa_call
#define gsUdpEngineIsInitialized main_02054564_usa_call
#define gsifree target_0205122c
#define ArrayFree target_0204f7b8
#define UTF8ToUCS2StringLen target_02053d30
#define gsiXmlUtilWriteString target_0205638c
#define Strlen_020ab40c target_020ab40c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ArrayFree();
extern int gsifree();
extern int UTF8ToUCS2StringLen();
extern int target_02053db0();
extern int target_020551a4();
extern int gsiXmlUtilWriteString();
extern int target_0205a3dc();
extern int target_0205a3fc();
extern int target_0205a474();
extern int Strlen_020ab40c();

int  main_0205330c_usa_call(int a1)
{
  int v2;
  int v3;
  int v4;
  int v5;
  int v6;

  if ( a1 == 0 )
    return 1;
  *(u32 *)(a1 + 20) = 0;
  *(u32 *)(a1 + 24) = 0;
  v2 = 0x67452301u;
  *(u16 *)(a1 + 28) = 0;
  v3 = 0xefcdab89u;
  *(u32 *)a1 = v2;
  v4 = 0x98badcfeu;
  *(u32 *)(a1 + 4) = v3;
  v5 = 0x10325476u;
  *(u32 *)(a1 + 8) = v4;
  v6 = 0xc3d2e1f0u;
  *(u32 *)(a1 + 12) = v5;
  *(u32 *)(a1 + 16) = v6;
  *(u32 *)(a1 + 96) = 0;
  *(u32 *)(a1 + 100) = 0;
  return 0;
}

int  gsiSoapTaskThink(int a1)
{
  if ( *(u32 *)(a1 + 48) != 0 )
    return 4;
  target_0205a3dc(*(u32 *)(a1 + 40));
  return 1;
}

int  main_02053a40_usa_call(int *a1)
{
  int result;

  result = a1[12];
  if ( result == 0 )
  {
    if ( a1[10] >= 0 )
      target_0205a3fc();
    a1[11] = 18;
    a1[12] = 1;
    return 1;
  }
  return result;
}

int  main_02053a78_usa_call(int a1)
{
  return (*(int ( **)(u32, u32, u32, u32))a1)(
           *(u32 *)(a1 + 44),
           *(u32 *)(a1 + 16),
           *(u32 *)(a1 + 20),
           *(u32 *)(a1 + 32));
}

int  main_02053a9c_usa_call(u32 *a1)
{
  int v2;

  if ( a1[5] != 0 )
    target_020551a4();
  v2 = a1[6];
  if ( v2 != 0 )
    gsifree(v2);
  if ( a1[7] != 0 )
    target_0205a474();
  gsifree((int)a1);
  return 1;
}

int  main_02053c58_usa_call(int a1, int a2)
{
  int v4;

  v4 = Strlen_020ab40c(a1);
  return UTF8ToUCS2StringLen(a1, a2, v4);
}

u32 main_02053db0_usa(void)
{
    return 0x21ccd28u;
}

int gsUdpEngineIsInitialized()
{
  return *((u32 *)target_02053db0() + 3);
}

int  main_02054e28_usa_body(unsigned short *a1)
{
  unsigned short *v1;
  int v2;

  v1 = a1;
  do
    v2 = *v1++;
  while ( v2 != 0 );
  return v1 - a1 - 1;
}

int  main_02055188_usa_call(int *a1)
{
  gsifree(*a1);
  return gsifree((int)a1);
}

int  main_020551a4_usa_call(u32 **a1)
{
  ArrayFree(a1[1]);
  ArrayFree(*a1);
  return gsifree((int)a1);
}

int  main_020551c8_usa_call(int a1)
{
  if ( gsiXmlUtilWriteString(a1, 0x20c432cu) == 0 )
    return 0;
  *(u32 *)(a1 + 12) = 1;
  return 1;
}

void main_020551f0_usa_call(void)
{
}

void main_020551f4_usa_call(void)
{
}

u32 main_020551f8_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return v0;
}

u32 main_02055200_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    return v0;
}
