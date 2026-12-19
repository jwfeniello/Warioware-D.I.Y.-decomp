typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_02229764();
extern int target_02229794();
extern int target_02229808();
extern int target_02229820();
extern int target_0222de28();
extern int target_022391c0();
extern int target_022392b4();
extern int target_022392b8();
extern int target_02239e8c();
extern int target_0223a010();
extern int target_0223a014();
extern int target_0223a5f0();
extern int target_0223a5f4();
extern int target_0223a5f8();
extern int target_0223a8b8();
extern int target_0223a9b8();
extern int target_0223d1e0();
extern int target_0223d8d0();
extern int target_0223e7c0();
extern int target_0223e804();
extern int target_0223e818();
extern int target_022429bc();
extern int target_022429e0();
extern int target_02242be0();
extern int target_022434d0();

int ov030_02238d08_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    target_02229764();
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 21, 8);
    return target_0222de28((int)0x2238d58u);
  }
  return result;
}

int  ov030_02238e24_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return target_0222de28((int)0x2238e50u);
  }
  return result;
}

int  ov030_02238e50_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
    return target_0222de28((int)0x2238ce8u);
  return result;
}

int ov030_022390e8_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 20, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 20);
  return target_0222de28((int)0x223913cu);
}

int ov030_02239178_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    result = target_0223d8d0();
    if ( result != 1 )
    {
      target_02229808();
      return target_0222de28((int)0x22391acu);
    }
  }
  return result;
}

int ov030_022391ac_usa_call()
{
  int v0;
  int v1;

  v0 = target_022391c0();
  v1 = target_022392b4(v0);
  return target_022392b8(v1);
}

void ov030_022392b4_usa_call(void)
{
}

int  ov030_02239abc_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
  {
    target_02229808();
    return target_0222de28((int)0x22391acu);
  }
  return result;
}

int ov030_02239dc0_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 20, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 20);
  return target_0222de28((int)0x2239e14u);
}

int ov030_02239e50_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x2239e78u);
  }
  return result;
}

int ov030_02239e78_usa_call()
{
  int v0;
  int v1;

  v0 = target_02239e8c();
  v1 = target_0223a010(v0);
  return target_0223a014(v1);
}

void ov030_0223a010_usa_call(void)
{
}

int ov030_0223a068_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x223a088u);
}

int ov030_0223a5a8_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
      return target_0222de28((int)0x223a5dcu);
  }
  return result;
}

int ov030_0223a5dc_usa_call()
{
  int v0;
  int v1;

  v0 = target_0223a5f0();
  v1 = target_0223a5f4(v0);
  return target_0223a5f8(v1);
}

void ov030_0223a5f0_usa_call(void)
{
}

void ov030_0223a5f4_usa_call(void)
{
}

void ov030_0223a5f8_usa_call(void)
{
}

int ov030_0223a5fc_usa_call()
{
  target_022429e0(3, 0, 21, 8);
  return target_0222de28((int)0x223a624u);
}

int ov030_0223a624_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
    return target_0222de28((int)0x223a648u);
  return result;
}

int ov030_0223a850_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x223a884u);
}

int ov030_0223a884_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
    return target_0222de28((int)0x223a8a8u);
  return result;
}

int ov030_0223a8a8_usa_call()
{
  int v0;

  v0 = target_0223a9b8();
  return target_0223a8b8(v0);
}

void ov030_0223a8b8_usa_call(void)
{
}
