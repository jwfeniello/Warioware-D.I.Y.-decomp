typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_02229794();
extern int target_022297a8();
extern int target_02229820();
extern int target_0222de28();
extern int target_02231404();
extern int target_02231588();
extern int target_022315c0();
extern int target_022315c4();
extern int target_022317fc();
extern int target_02231ad0();
extern int target_02231b0c();
extern int target_02231ec8();
extern int target_02231f78();
extern int target_0223d1e0();
extern int target_0223d248();
extern int target_0223e7c0();
extern int target_0223e804();
extern int target_0223e818();
extern int target_022429bc();
extern int target_022429e0();
extern int target_02242be0();
extern int target_022434d0();
extern int target_02243a0c();
extern int target_02243cbc();
extern int target_02244ad0();

int ov030_02230f00_usa_call()
{
  target_02229820();
  target_02242be0(8);
  return target_0222de28((int)0x2230f20u);
}

int ov030_0223117c_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x22311b0u);
}

int ov030_022311b0_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
    return target_0222de28((int)0x22311d4u);
  return result;
}

int ov030_022311d4_usa_call()
{
  int result;

  result = target_0223e804();
  if ( result != -2 )
    return target_0222de28((int)0x22311f8u);
  return result;
}

void ov030_02231268_usa_call(void)
{
}

void ov030_0223126c_usa_call(void)
{
}

u32 ov030_022313f0_usa(void)
{
    *(volatile u8 *)0x2255724u = 1u;
    return 0x2255724u;
}

int ov030_022314f0_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x2231524u);
}

int ov030_02231550_usa_call()
{
  int result;

  result = target_02229794();
  if ( result != -2 )
    return target_0222de28((int)0x2231574u);
  return result;
}

int ov030_02231574_usa_call()
{
  int v0;
  int v1;

  v0 = target_02231588();
  v1 = target_022315c0(v0);
  return target_022315c4(v1);
}

int ov030_02231588_usa_call()
{
  int result;

  if ( target_02243cbc(2) != 0 )
    return target_022297a8(0);
  result = target_02231404();
  if ( result != 0 )
    return target_022297a8(0);
  return result;
}

void ov030_022315c0_usa_call(void)
{
}

int ov030_022315c4_usa_call()
{
  int result;

  result = target_02229794();
  if ( result == 0 )
  {
    target_0223d248();
    target_0223d1e0(7);
    return target_0222de28((int)0x22315f0u);
  }
  return result;
}

int ov030_02231924_usa_call()
{
  target_022429e0(2, 1, 1, 8);
  target_022429e0(2, 0, 21, 8);
  target_022434d0(1, 1);
  target_022434d0(0, 21);
  return target_0222de28((int)0x2231978u);
}

int ov030_02231ad0_usa_call()
{
  int result;

  if ( target_02243cbc(2) != 0 )
    return target_022297a8(0);
  result = target_022317fc();
  if ( result != 0 )
    return target_022297a8(0);
  return result;
}

void ov030_02231b08_usa_call(void)
{
}

int  ov030_02231cd4_usa_call(int a1)
{
  target_02243a0c(a1);
  target_02244ad0(0);
  target_02231ad0();
  return target_02231b0c();
}

int  ov030_02231cf0_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return target_0222de28((int)0x2231d1cu);
  }
  return result;
}

int ov030_02231d1c_usa_call()
{
  int result;

  result = target_0223e818();
  if ( result == 0 )
    return target_0222de28((int)0x2231b58u);
  return result;
}

int ov030_02231e60_usa_call()
{
  target_022429e0(2, 0, 21, 8);
  target_022434d0(0, 21);
  return target_0222de28((int)0x2231e94u);
}

int ov030_02231e94_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
    return target_0222de28((int)0x2231eb8u);
  return result;
}

int ov030_02231eb8_usa_call()
{
  int v0;

  v0 = target_02231f78();
  return target_02231ec8(v0);
}

void ov030_02231ec8_usa_call(void)
{
}

int ov030_02231ecc_usa_call()
{
  target_022429e0(3, 1, 1, 8);
  target_022429e0(3, 0, 21, 8);
  return target_0222de28((int)0x2231f08u);
}
