/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilAddressSettings_FadeIn ov030_022357d8_usa_call
#define DWCUtilAddressSettings_WaitFadeIn ov030_0223582c_usa_call
#define DWCUtilAddressSettings_Main ov030_02235860_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_BTNlGet target_02229794
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlSet target_022297a8
#define DWCi_BTNlEnable target_02229808
#define DWCi_BTNlDisable target_02229820
#define DWCUtilAddressSettings_HandleInput target_02235870
#define DWCUtilAddressSettings_HandleScrollbar target_02235d98
#define DWCi_SBlDisable target_0223bb84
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
extern int DWCi_BTNlEnable();
extern int DWCi_BTNlDisable();
extern int DWCi_ChangeScene();
extern int target_0223520c();
extern int target_0223522c();
extern int target_02235230();
extern int DWCUtilAddressSettings_HandleInput();
extern int DWCUtilAddressSettings_HandleScrollbar();
extern int DWCi_SBlDisable();
extern int target_0223d1e0();
extern int target_022429bc();
extern int DWCi_EFFlFade();
extern int target_02242be0();
extern int DWCi_GXlVisible();
extern int target_02243cbc();

int ov030_022351d0_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x22351f8u);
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
    return DWCi_BTNlSet(0);
  return result;
}

void ov030_0223522c_usa_call(void)
{
}

int ov030_02235230_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result == 0 )
  {
    target_0223d1e0(6);
    return DWCi_ChangeScene((int)0x2235258u);
  }
  return result;
}

int ov030_02235258_usa_call()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x2235278u);
}

int ov030_02235278_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    DWCi_BTNlEnd();
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 21, 8);
    return DWCi_ChangeScene((int)0x22352c8u);
  }
  return result;
}

void ov030_0223537c_usa(u32 arg0)
{
    *(volatile u32 *)0x2255748u = arg0;
}

int DWCUtilAddressSettings_FadeIn()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 29, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 29);
  return DWCi_ChangeScene((int)0x223582cu);
}

int DWCUtilAddressSettings_WaitFadeIn()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
      return DWCi_ChangeScene((int)0x2235860u);
  }
  return result;
}

int DWCUtilAddressSettings_Main()
{
  int v0;

  v0 = DWCUtilAddressSettings_HandleInput();
  return DWCUtilAddressSettings_HandleScrollbar(v0);
}

int  ov030_02235ff4_usa_call(int a1)
{
  DWCi_SBlDisable(a1);
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x2236014u);
}

int ov030_02236014_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 29, 8);
    return DWCi_ChangeScene((int)0x2236060u);
  }
  return result;
}
