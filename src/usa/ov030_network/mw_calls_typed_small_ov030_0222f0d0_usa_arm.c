/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SVC_WaitByLoop target_02094bdc
#define TerminateAndHalt target_0209bbe4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SVC_WaitByLoop();
extern int TerminateAndHalt();
extern int target_02229764();
extern int target_02229794();
extern int target_022297a8();
extern int target_022297dc();
extern int target_02229808();
extern int target_02229820();
extern int target_02229cf4();
extern int target_02229dc8();
extern int target_02229f28();
extern int target_0222a320();
extern int target_0222de28();
extern int target_0222de38();
extern int target_0222f30c();
extern int target_0222f428();
extern int target_0222f448();
extern int target_0222f44c();
extern int target_0222f548();
extern int target_0222f5c8();
extern int target_0222f898();
extern int target_0222f8b8();
extern int target_0222f8bc();
extern int target_0223ce28();
extern int target_0223d1e0();
extern int target_0223e818();
extern int target_022429bc();
extern int target_022429e0();
extern int target_02242be0();
extern int target_0224312c();
extern int target_022434d0();
extern int target_02243524();
extern int target_02243cbc();

void ov030_0222f0d0_usa_call(void)
{
}

int ov030_0222f13c_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x222f15cu);
}

int ov030_0222f2c8_usa_call()
{
  int result;

  result = target_0223e818();
  if ( result == 0 )
    return target_0222de28((int)0x222f13cu);
  return result;
}

int ov030_0222f2e8_usa_call()
{
  int v0;

  target_0222f30c();
  v0 = target_02229f28(25);
  target_0223ce28(v0);
  return target_0222de28((int)0x222f38cu);
}

int ov030_0222f38c_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x222f3c0u);
}

int ov030_0222f3ec_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x222f414u);
  }
  return result;
}

int ov030_0222f414_usa_call()
{
  int v0;
  int v1;

  v0 = target_0222f428();
  v1 = target_0222f448(v0);
  return target_0222f44c(v1);
}

int ov030_0222f428_usa_call()
{
  int result;

  result = target_02243cbc(1);
  if ( result != 0 )
    return target_022297a8(0);
  return result;
}

void ov030_0222f448_usa_call(void)
{
}

int ov030_0222f44c_usa_call()
{
  int result;

  result = target_02229794();
  if ( result == 0 )
  {
    target_0223d1e0(6);
    return target_0222de28((int)0x222f474u);
  }
  return result;
}

int ov030_0222f474_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x222f494u);
}

int ov030_0222f494_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    target_022429e0(3, 1, 63, 64);
    target_022429e0(3, 0, 63, 64);
    return target_0222de28((int)0x222f4e0u);
  }
  return result;
}

int ov030_0222f4e0_usa_call()
{
  int result;
  int v1;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
    {
      v1 = SVC_WaitByLoop(0x1000000);
      return TerminateAndHalt(v1);
    }
  }
  return result;
}

int ov030_0222f514_usa_call()
{
  int v0;

  target_0222f548();
  target_0222a320(17);
  v0 = target_02229cf4(58, -1, 0);
  target_0222f5c8(v0);
  return target_0222de28((int)0x222f7ccu);
}

int ov030_0222f7cc_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 21, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 21);
  return target_0222de28((int)0x222f820u);
}

int ov030_0222f85c_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
  {
    target_02229808();
    return target_0222de28((int)0x222f884u);
  }
  return result;
}

int ov030_0222f884_usa_call()
{
  int v0;
  int v1;

  v0 = target_0222f898();
  v1 = target_0222f8b8(v0);
  return target_0222f8bc(v1);
}

int ov030_0222f898_usa_call()
{
  int result;

  result = target_02243cbc(2);
  if ( result != 0 )
    return target_022297a8(0);
  return result;
}

void ov030_0222f8b8_usa_call(void)
{
}

int ov030_0222f8bc_usa_call()
{
  int result;

  result = target_02229794();
  if ( result == 0 )
  {
    target_0223d1e0(7);
    return target_0222de28((int)0x222f8e4u);
  }
  return result;
}

int ov030_0222f8e4_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x222f904u);
}

int ov030_0222f904_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    target_02229764();
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 21, 8);
    return target_0222de28((int)0x222f954u);
  }
  return result;
}

int ov030_0222f954_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
    {
      result = target_022297dc();
      if ( result != 0 )
      {
        target_0224312c(0);
        target_02229dc8();
        target_02243524(1, 1);
        target_02243524(0, 21);
        target_0222de38(0, 1);
        return target_0222de28((int)0x222f9c4u);
      }
    }
  }
  return result;
}

int ov030_0222fc28_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 20, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 20);
  return target_0222de28((int)0x222fc7cu);
}
