/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawConnectionErrorMessage target_02234dec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_02229794();
extern int target_02229808();
extern int target_02229820();
extern int target_02229dc8();
extern int target_0222a590();
extern int target_0222a8f4();
extern int target_0222a928();
extern int target_0222a93c();
extern int target_0222a950();
extern int target_0222c578();
extern int target_0222c5ac();
extern int target_0222de28();
extern int target_0222de38();
extern int target_0222de74();
extern int target_022324c0();
extern int target_02232714();
extern int target_02232984();
extern int target_02233838();
extern int target_022339f8();
extern int target_022343c8();
extern int target_0223476c();
extern int target_02234d6c();
extern int DrawConnectionErrorMessage();
extern int target_0223bb6c();
extern int target_0223d1e0();
extern int target_0223e7c0();
extern int target_0223e804();
extern int target_0223e818();
extern int target_022429bc();
extern int target_022429e0();
extern int target_02242be0();
extern int target_0224312c();
extern int target_022434d0();
extern int target_02243524();

int ov030_02231f08_usa_call()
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

int ov030_022323f4_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 29, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 29);
  return target_0222de28((int)0x2232448u);
}

int ov030_02232484_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x22324acu);
  }
  return result;
}

int ov030_022324ac_usa_call()
{
  int v0;
  int v1;

  v0 = target_022324c0();
  v1 = target_02232714(v0);
  return target_02232984(v1);
}

int ov030_02232a90_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x2232ab0u);
}

int  ov030_022334f4_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return target_0222de28((int)0x2233520u);
  }
  return result;
}

int ov030_02233520_usa_call()
{
  int result;
  int v1;

  result = target_0223e818();
  if ( result == 0 )
  {
    v1 = target_02229808();
    target_0223bb6c(v1);
    return target_0222de28((int)0x22324acu);
  }
  return result;
}

int ov030_02233738_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 21, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 21);
  return target_0222de28((int)0x223378cu);
}

int ov030_0223378c_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
    {
      target_0222a590();
      target_0223d1e0(20);
      if ( *(u8 *)(*(u32 *)0x2255740u + 41) == 0 )
        target_0222a93c(0);
      if ( *(u8 *)(*(u32 *)0x2255740u + 41) == 32 )
        target_0222a950(0);
      return target_0222de28((int)0x2233808u);
    }
  }
  return result;
}

int ov030_02233808_usa_call()
{
  int result;

  result = target_0222a928();
  if ( result != 255 )
    return target_0222de28((int)0x2233828u);
  return result;
}

int ov030_02233828_usa_call()
{
  int v0;

  v0 = target_02233838();
  return target_022339f8(v0);
}

void ov030_022339f8_usa_call(void)
{
}

int ov030_022339fc_usa_call()
{
  target_02242be0(8);
  return target_0222de28((int)0x2233a18u);
}

int ov030_02233a18_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    target_0222a8f4();
    target_0223d1e0(21);
    return target_0222de28((int)0x2233a48u);
  }
  return result;
}

int  ov030_02234018_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return target_0222de28((int)0x2234044u);
  }
  return result;
}

int ov030_022342b8_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 21, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 21);
  return target_0222de28((int)0x223430cu);
}

int ov030_02234398_usa_call()
{
  int result;

  result = target_0222c5ac();
  if ( result != 31 )
    return target_0222de28((int)0x22343b8u);
  return result;
}

int ov030_022343b8_usa_call()
{
  int v0;

  v0 = target_022343c8();
  return target_0223476c(v0);
}

void ov030_0223476c_usa_call(void)
{
}

int ov030_02234770_usa_call()
{
  target_02242be0(8);
  return target_0222de28((int)0x223478cu);
}

int ov030_0223478c_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    target_0222c578();
    target_0223d1e0(21);
    return target_0222de28((int)0x22347bcu);
  }
  return result;
}

int  ov030_02234ce0_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return target_0222de28((int)0x2234d0cu);
  }
  return result;
}

int ov030_02234d50_usa_call()
{
  int v0;

  v0 = target_02234d6c();
  DrawConnectionErrorMessage(v0);
  return target_0222de28((int)0x2235160u);
}

int ov030_02235160_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x2235194u);
}
