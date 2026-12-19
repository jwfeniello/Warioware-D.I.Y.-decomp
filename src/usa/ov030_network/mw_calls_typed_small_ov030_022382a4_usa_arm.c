/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_Sleep target_020936b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OS_Sleep();
extern int target_02229794();
extern int target_022297a8();
extern int target_02229808();
extern int target_02229820();
extern int target_02229dc8();
extern int target_0222de28();
extern int target_0222de38();
extern int target_0222de74();
extern int target_02238414();
extern int target_022384c4();
extern int target_022384f8();
extern int target_022386f8();
extern int target_02238730();
extern int target_02238734();
extern int target_022388bc();
extern int target_02238b6c();
extern int target_02238c94();
extern int target_02238cb8();
extern int target_02238cbc();
extern int target_0223d1e0();
extern int target_0223d248();
extern int target_0223e7c0();
extern int target_0223e804();
extern int target_0223e818();
extern int target_022429bc();
extern int target_022429e0();
extern int target_02242be0();
extern int target_0224312c();
extern int target_022434d0();
extern int target_02243524();
extern int target_02243cbc();

int  ov030_022382a4_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return target_0222de28((int)0x22382d0u);
  }
  return result;
}

int  ov030_022382d0_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
    return target_0222de28((int)0x223808cu);
  return result;
}

int ov030_022383ac_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x22383e0u);
}

int ov030_022383e0_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
    return target_0222de28((int)0x2238404u);
  return result;
}

int ov030_02238404_usa_call()
{
  int v0;

  v0 = target_022384c4();
  return target_02238414(v0);
}

void ov030_02238414_usa_call(void)
{
}

int ov030_02238418_usa_call()
{
  target_022429e0(3, 1, 1, 8);
  target_022429e0(3, 0, 21, 8);
  return target_0222de28((int)0x2238454u);
}

int ov030_02238454_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
    {
      target_0224312c(0);
      target_02229dc8();
      target_02243524(1, 1);
      target_02243524(0, 21);
      target_0222de38(0, 0);
      target_0222de74(0, 1);
      return target_0222de28((int)0x223aa28u);
    }
  }
  return result;
}

int ov030_0223861c_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 21, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 21);
  return target_0222de28((int)0x2238670u);
}

int ov030_022386b0_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x22386d8u);
  }
  return result;
}

int ov030_022386d8_usa_call()
{
  int v0;
  int v1;
  int v2;
  int v3;

  v0 = OS_Sleep(10);
  v1 = target_022388bc(v0);
  v2 = target_022386f8(v1);
  v3 = target_02238730(v2);
  return target_02238734(v3);
}

int ov030_022386f8_usa_call()
{
  int result;

  if ( target_02243cbc(2) != 0 )
    return target_022297a8(0);
  result = target_022384f8();
  if ( result != 0 )
    return target_022297a8(0);
  return result;
}

void ov030_02238730_usa_call(void)
{
}

int ov030_02238734_usa_call()
{
  int result;

  result = target_02229794();
  if ( result == 0 )
  {
    target_0223d248();
    target_0223d1e0(7);
    return target_0222de28((int)0x2238760u);
  }
  return result;
}

int ov030_02238760_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x2238780u);
}

int  ov030_02238940_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return target_0222de28((int)0x223896cu);
  }
  return result;
}

int  ov030_0223896c_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
    return target_0222de28((int)0x2238760u);
  return result;
}

int ov030_02238a9c_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 21, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 21);
  return target_0222de28((int)0x2238af0u);
}

int ov030_02238b2c_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x2238b54u);
  }
  return result;
}

int ov030_02238b54_usa_call()
{
  int v0;
  int v1;
  int v2;

  v0 = target_02238c94();
  v1 = target_02238cb8(v0);
  v2 = target_02238cbc(v1);
  return target_02238b6c(v2);
}

int ov030_02238c94_usa_call()
{
  int result;

  result = target_02243cbc(2);
  if ( result != 0 )
  {
    target_0223d248();
    return target_022297a8(0);
  }
  return result;
}

void ov030_02238cb8_usa_call(void)
{
}

int ov030_02238cbc_usa_call()
{
  int result;

  result = target_02229794();
  if ( result == 0 )
  {
    target_0223d248();
    target_0223d1e0(7);
    return target_0222de28((int)0x2238ce8u);
  }
  return result;
}

int ov030_02238ce8_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x2238d08u);
}
