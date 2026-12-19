typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_02229764();
extern int target_02229794();
extern int target_022297a8();
extern int target_02229808();
extern int target_02229820();
extern int target_0222de28();
extern int target_0223520c();
extern int target_0223522c();
extern int target_02235230();
extern int target_02235870();
extern int target_02235d98();
extern int target_0223bb84();
extern int target_0223d1e0();
extern int target_022429bc();
extern int target_022429e0();
extern int target_02242be0();
extern int target_022434d0();
extern int target_02243cbc();

int ov030_022351d0_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x22351f8u);
  }
  return result;
}

int ov030_022351f8_usa_call()
{
  int v0;
  int v1;

  v0 = target_0223520c();
  v1 = target_0223522c(v0);
  return target_02235230(v1);
}

int ov030_0223520c_usa_call()
{
  int result;

  result = target_02243cbc(1);
  if ( result != 0 )
    return target_022297a8(0);
  return result;
}

void ov030_0223522c_usa_call(void)
{
}

int ov030_02235230_usa_call()
{
  int result;

  result = target_02229794();
  if ( result == 0 )
  {
    target_0223d1e0(6);
    return target_0222de28((int)0x2235258u);
  }
  return result;
}

int ov030_02235258_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x2235278u);
}

int ov030_02235278_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    target_02229764();
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 21, 8);
    return target_0222de28((int)0x22352c8u);
  }
  return result;
}

void ov030_0223537c_usa(u32 arg0)
{
    *(volatile u32 *)0x2255748u = arg0;
}

int ov030_022357d8_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 29, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 29);
  return target_0222de28((int)0x223582cu);
}

int ov030_0223582c_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
      return target_0222de28((int)0x2235860u);
  }
  return result;
}

int ov030_02235860_usa_call()
{
  int v0;

  v0 = target_02235870();
  return target_02235d98(v0);
}

int  ov030_02235ff4_usa_call(int a1)
{
  target_0223bb84(a1);
  target_02242be0(8);
  return target_0222de28((int)0x2236014u);
}

int ov030_02236014_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 29, 8);
    return target_0222de28((int)0x2236060u);
  }
  return result;
}
