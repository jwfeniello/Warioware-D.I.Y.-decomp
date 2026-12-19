/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncpy target_020ab4f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_02050664();
extern int target_02069ec4();
extern int target_0206a764();
extern int target_0206a800();
extern int target_0206c938();
extern int target_0206ca40();
extern int target_0206ddcc();
extern int target_0206e718();
extern int target_0206eb3c();
extern int target_0206eb98();
extern int target_0206ee6c();
extern int target_0206f0d8();
extern int target_0206f114();
extern int strncpy();

int  main_02069ec4_usa_call(int a1, int a2, int a3)
{
  strncpy(a1, a2, a3);
  *(u8 *)(a1 + a3 - 1) = 0;
  return a1 + a3;
}

int  main_0206a23c_usa_call(int *a1, int a2, int a3)
{
  int v3;
  int result;

  v3 = *a1;
  result = target_02069ec4(*a1, a3, 256);
  *(u32 *)(v3 + 1464) = a2;
  return result;
}

int  main_0206a370_usa_call(int a1, int a2, int a3)
{
  int v4;

  v4 = target_0206a800(a1, a2);
  if ( v4 == 0 )
    return 0;
  *(u32 *)(v4 + 8) = 0;
  return target_0206a764(v4, a3);
}

int  main_0206a7e0_usa_body(int a1)
{
  if ( a1 == 0 )
    return 0;
  if ( *(u32 *)(a1 + 4) == 2 )
    return *(u32 *)(a1 + 12);
  return a1 + 12;
}

u32 main_0206b91c_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    u32 v1 = *(volatile u32 *)(arg0 + 8u);
    return (v0 - v1);
}

int  main_0206b92c_usa_body(int *a1, char a2)
{
  int v2;
  int result;

  v2 = a1[2];
  a1[2] = v2 + 1;
  result = *a1;
  *(u8 *)(result + v2) = a2;
  return result;
}

int  main_0206c0ec_usa_call(int a1, int a2)
{
  int result;

  result = target_0206eb98();
  if ( result == 0 )
  {
    *(u32 *)(*(u32 *)a2 + 12) = 0;
    *(u32 *)(*(u32 *)a2 + 16) = 1;
    return 0;
  }
  return result;
}

int  main_0206c11c_usa_call(int a1, int a2)
{
  int result;

  result = target_0206eb98();
  if ( result == 0 )
  {
    *(u32 *)(*(u32 *)a2 + 12) = 2;
    *(u32 *)(*(u32 *)a2 + 16) = 0;
    return 0;
  }
  return result;
}

int  main_0206c2a8_usa_call(int a1, int a2, int a3)
{
  int v4;

  v4 = target_0206ee6c(*(u32 *)(a1 + 8), *(u32 *)a1, *(unsigned short *)(a1 + 4), a2, a3);
  if ( v4 == 0 )
    return 0;
  *(u32 *)(a1 + 136) = target_02050664(v4);
  return 1;
}

int  main_0206c62c_usa_call(int a1)
{
  target_0206c938();
  return target_0206eb3c(a1);
}

int  main_0206c644_usa_call(int a1)
{
  int result;

  result = target_0206ddcc();
  if ( result != 0 )
  {
    result = target_0206f0d8(a1);
    if ( result != 0 )
      return target_0206f114(a1);
  }
  return result;
}

int  main_0206c97c_usa_body(int a1)
{
  int v1;

  v1 = *(u32 *)(a1 + 12);
  if ( v1 < 5 )
    return 0;
  if ( v1 == 5 )
    return 1;
  if ( v1 == 6 )
    return 2;
  return 3;
}

u32 main_0206c9a4_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return v0;
}

u32 main_0206c9ac_usa(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 4u);
    return v0;
}

u32 main_0206c9b4_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    return v0;
}

u32 main_0206c9bc_usa(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 8u);
    return v0;
}

u32 main_0206c9c4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x54u);
    return v0;
}

u32 main_0206c9cc_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x54u);
    u32 v1 = *(volatile u32 *)(arg0 + 0x58u);
    return (v0 - v1);
}

u32 main_0206c9dc_usa_call(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return v0;
}

void main_0206c9e4_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x30u) = arg1;
}

void main_0206c9ec_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x40u) = arg1;
}

u32 main_0206c9f4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x40u);
    return v0;
}

u32 main_0206ca30_usa(u32 arg0, u32 arg1)
{
    return ((s32)((arg0 - arg1) << 16) >> 16);
}

int  main_0206cae8_usa_call(u32 *a1)
{
  if ( target_0206e718(a1) != 0 )
    return target_0206ca40(a1, 1, 4);
  else
    return 0;
}
