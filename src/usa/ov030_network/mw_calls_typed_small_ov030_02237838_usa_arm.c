/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlSet target_022297a8
#define DWCi_GXlVisible target_022434d0
#define OS_Sleep target_020936b0
#define DWCi_BTNlEnable target_02229808
#define DWCi_BTNlDisable target_02229820
#define DWCi_GXlInvisible target_02243524
#define DWCi_SetParam_ target_0222de38
#define SaveNetworkProfile target_0223cadc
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
extern int target_0222a37c();
extern int DWCi_ChangeScene();
extern int DWCi_SetParam_();
extern int target_02237888();
extern int target_022379e8();
extern int target_022379ec();
extern int target_02237a88();
extern int target_02237c0c();
extern int target_02237c44();
extern int target_02237c48();
extern int target_02237dd0();
extern int target_02237ea0();
extern int target_02238024();
extern int target_0223805c();
extern int target_02238060();
extern int target_022381cc();
extern int SaveNetworkProfile();
extern int target_0223d1e0();
extern int target_0223d248();
extern int target_0223e7c0();
extern int target_0223e804();
extern int target_0223e818();
extern int target_022429bc();
extern int DWCi_EFFlFade();
extern int target_02242be0();
extern int DWCi_GXlVisible();
extern int DWCi_GXlInvisible();
extern int target_02243cbc();

int ov030_02237838_usa_call()
{
  int result;

  result = target_0223e818();
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x2235860u);
  return result;
}

int ov030_02237868_usa_call()
{
  int v0;

  target_02237888();
  v0 = target_0222a37c();
  SaveNetworkProfile(v0);
  return DWCi_ChangeScene((int)0x223791cu);
}

int ov030_0223791c_usa_call()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 20, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 20);
  return DWCi_ChangeScene((int)0x2237970u);
}

int ov030_022379c0_usa_call()
{
  int v0;
  int v1;
  int result;

  v0 = target_022379e8();
  v1 = target_022379ec(v0);
  result = target_0223e818(v1);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x22379f0u);
  return result;
}

void ov030_022379e8_usa_call(void)
{
}

void ov030_022379ec_usa_call(void)
{
}

int ov030_022379f0_usa_call()
{
  DWCi_EFFlFade(3, 1, 1, 8);
  DWCi_EFFlFade(3, 0, 20, 8);
  return DWCi_ChangeScene((int)0x2237a2cu);
}

int ov030_02237a2c_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
    {
      target_02229dc8();
      DWCi_GXlInvisible(1, 1);
      DWCi_GXlInvisible(0, 20);
      DWCi_SetParam_(2, 1);
      return DWCi_ChangeScene((int)0x2238e70u);
    }
  }
  return result;
}

int ov030_02237b64_usa_call()
{
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x2237b98u);
}

int ov030_02237bc4_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x2237becu);
  }
  return result;
}

int ov030_02237bec_usa_call()
{
  int v0;
  int v1;
  int v2;
  int v3;

  v0 = OS_Sleep(10);
  v1 = target_02237dd0(v0);
  v2 = target_02237c0c(v1);
  v3 = target_02237c44(v2);
  return target_02237c48(v3);
}

int ov030_02237c0c_usa_call()
{
  int result;

  if ( target_02243cbc(2) != 0 )
    return DWCi_BTNlSet(0);
  result = target_02237a88();
  if ( result != 0 )
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_02237c44_usa_call(void)
{
}

int ov030_02237c48_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result == 0 )
  {
    target_0223d248();
    target_0223d1e0(7);
    return DWCi_ChangeScene((int)0x2237c74u);
  }
  return result;
}

int ov030_02237c74_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x2237c94u);
}

int  ov030_02237e54_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return DWCi_ChangeScene((int)0x2237e80u);
  }
  return result;
}

int  ov030_02237e80_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x2237c74u);
  return result;
}

int ov030_02237f7c_usa_call()
{
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x2237fb0u);
}

int ov030_02237fdc_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x2238004u);
  }
  return result;
}

int ov030_02238004_usa_call()
{
  int v0;
  int v1;
  int v2;
  int v3;

  v0 = OS_Sleep(10);
  v1 = target_022381cc(v0);
  v2 = target_02238024(v1);
  v3 = target_0223805c(v2);
  return target_02238060(v3);
}

int ov030_02238024_usa_call()
{
  int result;

  if ( target_02243cbc(2) != 0 )
    return DWCi_BTNlSet(0);
  result = target_02237ea0();
  if ( result != 0 )
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_0223805c_usa_call(void)
{
}

int ov030_02238060_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result == 0 )
  {
    target_0223d248();
    target_0223d1e0(7);
    return DWCi_ChangeScene((int)0x223808cu);
  }
  return result;
}

int ov030_0223808c_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x22380acu);
}
