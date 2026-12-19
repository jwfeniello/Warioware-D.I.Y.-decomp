typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_02050664();
extern int target_0206ba14();
extern int target_0206c938();
extern int target_0206eb3c();
extern int target_02070fc8();
extern int target_02071074();
extern int target_02071844();
extern int target_020722a8();

int  main_0206d498_usa_call(int a1)
{
  int result;

  result = *(u32 *)(a1 + 144);
  if ( result == 0 )
  {
    *(u32 *)(a1 + 144) = 1;
    result = target_02050664(1);
    *(u32 *)(a1 + 148) = result;
  }
  return result;
}

void main_0206eb80_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x20u) = arg1;
}

void  main_0206f14c_usa_call(u32 *a1)
{
  if ( a1[6] == 0 )
  {
    a1[6] = 1;
    target_0206c938((int)a1);
    if ( target_0206ba14(a1) != 0 )
      target_0206eb3c((int)a1);
  }
}

void main_0206f47c_usa_call(void)
{
}

int  main_02070f44_usa_call(int result, int a2)
{
  if ( result == 0 )
    result = (int)*(u32 *)0x20c5bacu;
  *(u32 *)(result + 160) = a2;
  return result;
}

int  main_02070f5c_usa_call(int result, int a2)
{
  if ( result == 0 )
    result = (int)*(u32 *)0x20c5bacu;
  *(u32 *)(result + 164) = a2;
  return result;
}

int  main_02070f74_usa_call(int result, int a2)
{
  if ( result == 0 )
    result = (int)*(u32 *)0x20c5bacu;
  *(u32 *)(result + 168) = a2;
  return result;
}

int  main_02070f8c_usa_call(int a1)
{
  int v1;

  v1 = a1;
  if ( a1 == 0 )
    v1 = (int)*(u32 *)0x20c5bacu;
  if ( *(u32 *)(v1 + 188) != 0 )
    target_02071074(v1);
  target_02070fc8(v1);
  return target_020722a8(v1);
}

int  main_02071268_usa_body(int a1, int a2)
{
  int v2;

  v2 = *(u32 *)(a1 + 256);
  if ( v2 >= 254 )
    return 0;
  if ( a2 < 1 || a2 > 254 )
    return 0;
  *(u32 *)(a1 + 256) = v2 + 1;
  *(u8 *)(a1 + v2) = a2;
  return 1;
}

int  main_02071474_usa_body(unsigned int a1)
{
  if ( a1 < 0x1A )
    return (unsigned char)(a1 + 65);
  if ( a1 < 0x34 )
    return (unsigned char)(a1 + 71);
  if ( a1 < 0x3E )
    return (unsigned char)(a1 - 4);
  if ( a1 == 62 )
    return 43;
  if ( a1 == 63 )
    return 47;
  return 0;
}

void main_020716c4_usa_body(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u8 *)arg0 = arg1;
    u32 v1 = *(volatile u8 *)arg2;
    u32 v2 = *(volatile u8 *)(arg2 + 1u);
    *(volatile u8 *)(arg0 + 1u) = v1;
    *(volatile u8 *)(arg0 + 2u) = v2;
    u32 v5 = *(volatile u8 *)(arg2 + 2u);
    u32 v6 = *(volatile u8 *)(arg2 + 3u);
    *(volatile u8 *)(arg0 + 3u) = v5;
    *(volatile u8 *)(arg0 + 4u) = v6;
    *(volatile u32 *)(arg0 + 0x578u) = 5u;
}

unsigned int  main_02071aa8_usa_call(unsigned int a1, int a2, int a3, u8 *a4, int a5, u8 *a6, int a7, u8 *a8)
{
  target_02071844(a1, a2, 0, a3, a4);
  target_02071844(a1, a2, 1, a5, a6);
  return target_02071844(a1, a2, 2, a7, a8);
}
