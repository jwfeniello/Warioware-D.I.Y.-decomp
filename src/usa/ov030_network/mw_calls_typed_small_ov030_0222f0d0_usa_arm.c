/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneoptmenu_procInit ov030_0222fc28_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlDisable target_02229820
#define DWCi_BTNlSet target_022297a8
#define DWCi_BTNlEnable target_02229808
#define DWCi_GXlInvisible target_02243524
#define SVC_WaitByLoop target_02094bdc
#define TerminateAndHalt target_0209bbe4
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_HLlLoad target_0222a320
#define DWCi_SetParam_ target_0222de38
#define DWCUtilInfoMenu_DrawConsoleInfo target_0222f5c8
#define DWCi_SETTINGlEraseAll target_0223ce28
#define DWCi_FNTlDeleteBgLcd target_0224312c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SVC_WaitByLoop();
extern int TerminateAndHalt();
extern int DWCi_BTNlEnd();
extern int DWCi_BTNlGet();
extern int DWCi_BTNlSet();
extern int DWCi_BTNlIsEnd();
extern int DWCi_BTNlEnable();
extern int DWCi_BTNlDisable();
extern int target_02229cf4();
extern int target_02229dc8();
extern int DWCi_CMNlMsgDraw();
extern int DWCi_HLlLoad();
extern int DWCi_ChangeScene();
extern int DWCi_SetParam_();
extern int target_0222f30c();
extern int target_0222f428();
extern int target_0222f448();
extern int target_0222f44c();
extern int target_0222f548();
extern int DWCUtilInfoMenu_DrawConsoleInfo();
extern int target_0222f898();
extern int target_0222f8b8();
extern int target_0222f8bc();
extern int DWCi_SETTINGlEraseAll();
extern int target_0223d1e0();
extern int target_0223e818();
extern int target_022429bc();
extern int DWCi_EFFlFade();
extern int target_02242be0();
extern int DWCi_FNTlDeleteBgLcd();
extern int DWCi_GXlVisible();
extern int DWCi_GXlInvisible();
extern int target_02243cbc();

void ov030_0222f0d0_usa_call(void)
{
}

int ov030_0222f13c_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x222f15cu);
}

int ov030_0222f2c8_usa_call()
{
  int result;

  result = target_0223e818();
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x222f13cu);
  return result;
}

int ov030_0222f2e8_usa_call()
{
  int v0;

  target_0222f30c();
  v0 = DWCi_CMNlMsgDraw(25);
  DWCi_SETTINGlEraseAll(v0);
  return DWCi_ChangeScene((int)0x222f38cu);
}

int ov030_0222f38c_usa_call()
{
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x222f3c0u);
}

int ov030_0222f3ec_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x222f414u);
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
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_0222f448_usa_call(void)
{
}

int ov030_0222f44c_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result == 0 )
  {
    target_0223d1e0(6);
    return DWCi_ChangeScene((int)0x222f474u);
  }
  return result;
}

int ov030_0222f474_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x222f494u);
}

int ov030_0222f494_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    DWCi_EFFlFade(3, 1, 63, 64);
    DWCi_EFFlFade(3, 0, 63, 64);
    return DWCi_ChangeScene((int)0x222f4e0u);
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
  DWCi_HLlLoad(17);
  v0 = target_02229cf4(58, -1, 0);
  DWCUtilInfoMenu_DrawConsoleInfo(v0);
  return DWCi_ChangeScene((int)0x222f7ccu);
}

int ov030_0222f7cc_usa_call()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x222f820u);
}

int ov030_0222f85c_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x222f884u);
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
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_0222f8b8_usa_call(void)
{
}

int ov030_0222f8bc_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result == 0 )
  {
    target_0223d1e0(7);
    return DWCi_ChangeScene((int)0x222f8e4u);
  }
  return result;
}

int ov030_0222f8e4_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x222f904u);
}

int ov030_0222f904_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    DWCi_BTNlEnd();
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 21, 8);
    return DWCi_ChangeScene((int)0x222f954u);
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
      result = DWCi_BTNlIsEnd();
      if ( result != 0 )
      {
        DWCi_FNTlDeleteBgLcd(0);
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 21);
        DWCi_SetParam_(0, 1);
        return DWCi_ChangeScene((int)0x222f9c4u);
      }
    }
  }
  return result;
}

int sceneoptmenu_procInit()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 20, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 20);
  return DWCi_ChangeScene((int)0x222fc7cu);
}
