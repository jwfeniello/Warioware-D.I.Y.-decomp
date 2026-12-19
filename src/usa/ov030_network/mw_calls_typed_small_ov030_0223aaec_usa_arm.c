/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetusbready1_procInit ov030_0223b370_usa_call
#define scenesetusbready1_procInit2 ov030_0223b3d0_usa_call
#define scenesetusbready1_procScene ov030_0223b3f8_usa_call
#define scenesetusbready1_input ov030_0223b40c_usa_call
#define scenesetusbready1_draw ov030_0223b444_usa_call
#define scenesetusbready1_endScene ov030_0223b494_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlSet target_022297a8
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlEnable target_02229808
#define DWCi_BTNlDisable target_02229820
#define DWCi_SetParam_ target_0222de38
#define DWCi_SetParam2_ target_0222de74
#define scenesetusbready_button_0223b088 target_0223b088
#define scenesetusbready1_button target_0223b448
#define DWCi_FNTlDeleteBgLcd target_0224312c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DWCi_BTNlGet();
extern int DWCi_BTNlSet();
extern int DWCi_BTNlEnable();
extern int DWCi_BTNlDisable();
extern int target_02229dc8();
extern int DWCi_ChangeScene();
extern int DWCi_SetParam_();
extern int DWCi_SetParam2_();
extern int target_0223ac04();
extern int target_0223ac08();
extern int target_0223ada4();
extern int target_0223ae54();
extern int target_0223b04c();
extern int target_0223b084();
extern int scenesetusbready_button_0223b088();
extern int target_0223b214();
extern int target_0223b40c();
extern int target_0223b444();
extern int scenesetusbready1_button();
extern int target_0223d1e0();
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

int ov030_0223aaec_usa_call()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 20, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 20);
  return DWCi_ChangeScene((int)0x223ab40u);
}

int ov030_0223abc8_usa_call()
{
  int v0;
  int v1;
  int result;
  int v3;

  v0 = target_0223ac04();
  v1 = target_0223ac08(v0);
  result = target_0223e804(v1);
  if ( result == 0 )
  {
    v3 = target_0223d1e0(6);
    target_0223e7c0(v3);
    target_0223d1e0(6);
    return DWCi_ChangeScene((int)0x223ac0cu);
  }
  return result;
}

void ov030_0223ac04_usa_call(void)
{
}

void ov030_0223ac08_usa_call(void)
{
}

int  ov030_0223ac0c_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
  {
    DWCi_EFFlFade(3, 0, 20, 8);
    return DWCi_ChangeScene((int)0x223ac40u);
  }
  return result;
}

int ov030_0223ac40_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
  {
    DWCi_GXlInvisible(0, 20);
    DWCi_SetParam_(0, 1);
    return DWCi_ChangeScene((int)0x223a368u);
  }
  return result;
}

int ov030_0223ad3c_usa_call()
{
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x223ad70u);
}

int ov030_0223ad70_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x223ad94u);
  return result;
}

int ov030_0223ad94_usa_call()
{
  int v0;

  v0 = target_0223ae54();
  return target_0223ada4(v0);
}

void ov030_0223ada4_usa_call(void)
{
}

int ov030_0223ada8_usa_call()
{
  DWCi_EFFlFade(3, 1, 1, 8);
  DWCi_EFFlFade(3, 0, 21, 8);
  return DWCi_ChangeScene((int)0x223ade4u);
}

int ov030_0223ade4_usa_call()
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
      DWCi_SetParam2_(0, 2);
      return DWCi_ChangeScene((int)0x223aa28u);
    }
  }
  return result;
}

int ov030_0223af80_usa_call()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x223afd4u);
}

int ov030_0223b010_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x223b038u);
  }
  return result;
}

int ov030_0223b038_usa_call()
{
  int v0;
  int v1;

  v0 = target_0223b04c();
  v1 = target_0223b084(v0);
  return scenesetusbready_button_0223b088(v1);
}

int ov030_0223b04c_usa_call()
{
  int result;

  if ( target_02243cbc(1) != 0 )
    DWCi_BTNlSet(1);
  result = target_02243cbc(2);
  if ( result != 0 )
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_0223b084_usa_call(void)
{
}

int ov030_0223b0d8_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x223b0f8u);
}

int scenesetusbready1_procInit()
{
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x223b3a4u);
}

int scenesetusbready1_procInit2()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x223b3f8u);
  }
  return result;
}

int scenesetusbready1_procScene()
{
  int v0;
  int v1;

  v0 = target_0223b40c();
  v1 = target_0223b444(v0);
  return scenesetusbready1_button(v1);
}

int scenesetusbready1_input()
{
  int result;

  if ( target_02243cbc(2) != 0 )
    return DWCi_BTNlSet(0);
  result = target_0223b214();
  if ( result != 0 )
    return DWCi_BTNlSet(0);
  return result;
}

void scenesetusbready1_draw(void)
{
}

int scenesetusbready1_endScene()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x223b4b4u);
}
