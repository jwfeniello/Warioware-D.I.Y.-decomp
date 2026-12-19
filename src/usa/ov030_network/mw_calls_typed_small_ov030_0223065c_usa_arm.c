/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_BTNlSet target_022297a8
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlEnable target_02229808
#define DWCi_GXlVisible target_022434d0
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlDisable target_02229820
#define DWCi_SetParam_ target_0222de38
#define DWCi_MOVlIsEnd target_0222e1a8
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlIsEnd target_022297dc
#define scenesetusbready_button_02230950 target_02230950
#define sceneoptmovfailure_button target_02230ea8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DWCi_BTNlEnd();
extern int DWCi_BTNlGet();
extern int DWCi_BTNlSet();
extern int DWCi_BTNlIsEnd();
extern int DWCi_BTNlEnable();
extern int DWCi_BTNlDisable();
extern int target_02229dc8();
extern int DWCi_ChangeScene();
extern int DWCi_SetParam_();
extern int DWCi_MOVlIsEnd();
extern int target_02230698();
extern int target_022306b8();
extern int target_022306bc();
extern int target_02230914();
extern int target_0223094c();
extern int scenesetusbready_button_02230950();
extern int target_02230bec();
extern int target_02230c90();
extern int target_02230e6c();
extern int target_02230ea4();
extern int sceneoptmovfailure_button();
extern int target_0223d1e0();
extern int target_022429bc();
extern int DWCi_EFFlFade();
extern int target_02242be0();
extern int DWCi_FNTlDeleteBgLcd();
extern int DWCi_GXlVisible();
extern int DWCi_GXlInvisible();
extern int target_02243cbc();

int ov030_0223065c_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x2230684u);
  }
  return result;
}

int ov030_02230684_usa_call()
{
  int v0;
  int v1;

  v0 = target_02230698();
  v1 = target_022306b8(v0);
  return target_022306bc(v1);
}

int ov030_02230698_usa_call()
{
  int result;

  result = target_02243cbc(1);
  if ( result != 0 )
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_022306b8_usa_call(void)
{
}

int ov030_022306bc_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result == 0 )
  {
    target_0223d1e0(6);
    return DWCi_ChangeScene((int)0x22306e4u);
  }
  return result;
}

int ov030_022306e4_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x2230704u);
}

int ov030_02230704_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    DWCi_BTNlEnd();
    DWCi_EFFlFade(3, 0, 21, 8);
    return DWCi_ChangeScene((int)0x2230740u);
  }
  return result;
}

int ov030_02230740_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
  {
    result = DWCi_BTNlIsEnd();
    if ( result != 0 )
    {
      DWCi_FNTlDeleteBgLcd(0);
      DWCi_GXlInvisible(0, 21);
      DWCi_SetParam_(0, 1);
      return DWCi_ChangeScene((int)0x2231424u);
    }
  }
  return result;
}

int ov030_02230858_usa_call()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x22308acu);
}

int ov030_022308d8_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x2230900u);
  }
  return result;
}

int ov030_02230900_usa_call()
{
  int v0;
  int v1;

  v0 = target_02230914();
  v1 = target_0223094c(v0);
  return scenesetusbready_button_02230950(v1);
}

int ov030_02230914_usa_call()
{
  int result;

  if ( target_02243cbc(1) != 0 )
    DWCi_BTNlSet(1);
  result = target_02243cbc(2);
  if ( result != 0 )
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_0223094c_usa_call(void)
{
}

int ov030_022309a0_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x22309c0u);
}

int ov030_02230b78_usa_call()
{
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x2230bacu);
}

int ov030_02230bac_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
  {
    result = DWCi_MOVlIsEnd();
    if ( result != 0 )
      return DWCi_ChangeScene((int)0x2230bdcu);
  }
  return result;
}

int ov030_02230bdc_usa_call()
{
  int v0;

  v0 = target_02230c90();
  return target_02230bec(v0);
}

void ov030_02230bec_usa_call(void)
{
}

int ov030_02230bf0_usa_call()
{
  DWCi_EFFlFade(3, 1, 1, 8);
  DWCi_EFFlFade(3, 0, 21, 8);
  return DWCi_ChangeScene((int)0x2230c2cu);
}

int ov030_02230c2c_usa_call()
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
      DWCi_SetParam_(0, 1);
      return DWCi_ChangeScene((int)0x222f9c4u);
    }
  }
  return result;
}

int ov030_02230e24_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    result = DWCi_MOVlIsEnd();
    if ( result != 0 )
    {
      DWCi_BTNlEnable();
      return DWCi_ChangeScene((int)0x2230e58u);
    }
  }
  return result;
}

int ov030_02230e58_usa_call()
{
  int v0;
  int v1;

  v0 = target_02230e6c();
  v1 = target_02230ea4(v0);
  return sceneoptmovfailure_button(v1);
}

int ov030_02230e6c_usa_call()
{
  int result;

  if ( target_02243cbc(1) != 0 )
    DWCi_BTNlSet(1);
  result = target_02243cbc(2);
  if ( result != 0 )
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_02230ea4_usa_call(void)
{
}
