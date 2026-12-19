/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlSet target_022297a8
#define DWCi_BTNlEnable target_02229808
#define DWCi_BTNlDisable target_02229820
#define DWCi_GXlInvisible target_02243524
#define OS_Sleep target_020936b0
#define DWCi_SetParam_ target_0222de38
#define DWCi_SetParam2_ target_0222de74
#define DWCi_FNTlDeleteBgLcd target_0224312c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OS_Sleep();
extern int DWCi_BTNlGet();
extern int DWCi_BTNlSet();
extern int DWCi_BTNlEnable();
extern int DWCi_BTNlDisable();
extern int target_02229dc8();
extern int DWCi_ChangeScene();
extern int DWCi_SetParam_();
extern int DWCi_SetParam2_();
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
extern int DWCi_EFFlFade();
extern int target_02242be0();
extern int DWCi_FNTlDeleteBgLcd();
extern int DWCi_GXlVisible();
extern int DWCi_GXlInvisible();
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
    return DWCi_ChangeScene((int)0x22382d0u);
  }
  return result;
}

int  ov030_022382d0_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x223808cu);
  return result;
}

int ov030_022383ac_usa_call()
{
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x22383e0u);
}

int ov030_022383e0_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x2238404u);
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
  DWCi_EFFlFade(3, 1, 1, 8);
  DWCi_EFFlFade(3, 0, 21, 8);
  return DWCi_ChangeScene((int)0x2238454u);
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
      DWCi_FNTlDeleteBgLcd(0);
      target_02229dc8();
      DWCi_GXlInvisible(1, 1);
      DWCi_GXlInvisible(0, 21);
      DWCi_SetParam_(0, 0);
      DWCi_SetParam2_(0, 1);
      return DWCi_ChangeScene((int)0x223aa28u);
    }
  }
  return result;
}

int ov030_0223861c_usa_call()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x2238670u);
}

int ov030_022386b0_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x22386d8u);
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
    return DWCi_BTNlSet(0);
  result = target_022384f8();
  if ( result != 0 )
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_02238730_usa_call(void)
{
}

int ov030_02238734_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result == 0 )
  {
    target_0223d248();
    target_0223d1e0(7);
    return DWCi_ChangeScene((int)0x2238760u);
  }
  return result;
}

int ov030_02238760_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x2238780u);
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
    return DWCi_ChangeScene((int)0x223896cu);
  }
  return result;
}

int  ov030_0223896c_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x2238760u);
  return result;
}

int ov030_02238a9c_usa_call()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x2238af0u);
}

int ov030_02238b2c_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x2238b54u);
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
    return DWCi_BTNlSet(0);
  }
  return result;
}

void ov030_02238cb8_usa_call(void)
{
}

int ov030_02238cbc_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result == 0 )
  {
    target_0223d248();
    target_0223d1e0(7);
    return DWCi_ChangeScene((int)0x2238ce8u);
  }
  return result;
}

int ov030_02238ce8_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x2238d08u);
}
