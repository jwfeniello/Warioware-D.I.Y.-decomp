/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaplist_procInit ov030_022323f4_usa_call
#define scenesetaplist_procInit2 ov030_02232484_usa_call
#define scenesetaplist_procScene ov030_022324ac_usa_call
#define scenesetaplist_endScene ov030_02232a90_usa_call
#define scenesetedit32_procInit ov030_02233738_usa_call
#define scenesetedit32_procInit1 ov030_0223378c_usa_call
#define scenesetedit32_procInit2 ov030_02233808_usa_call
#define scenesetedit32_procScene ov030_02233828_usa_call
#define scenesetedit32_draw ov030_022339f8_usa_call
#define DWCUtilWepKeyboard_StartClose ov030_022339fc_usa_call
#define scenesetedit32_endScene1 ov030_02233a18_usa_call
#define sceneseteditaddress_procInit ov030_022342b8_usa_call
#define sceneseteditaddress_procInit2 ov030_02234398_usa_call
#define sceneseteditaddress_procScene ov030_022343b8_usa_call
#define sceneseteditaddress_draw ov030_0223476c_usa_call
#define DWCUtilAddressEdit_EndEntry ov030_02234770_usa_call
#define sceneseteditaddress_endScene1 ov030_0223478c_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlEnable target_02229808
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlDisable target_02229820
#define DWCi_KBlInit target_0222a590
#define DWCi_KBlEnd target_0222a8f4
#define DWCi_KBlGet target_0222a928
#define DWCi_KBlSetErase target_0222a93c
#define DWCi_KBlSetInput target_0222a950
#define DWCi_KB10lEnd target_0222c578
#define DWCi_KB10lGet target_0222c5ac
#define DWCi_SetParam_ target_0222de38
#define DWCi_SetParam2_ target_0222de74
#define scenesetaplist_input target_022324c0
#define scenesetaplist_draw target_02232714
#define scenesetaplist_button target_02232984
#define scenesetedit32_input target_02233838
#define sceneseteditaddress_input target_022343c8
#define DrawConnectionErrorMessage target_02234dec
#define DWCi_SBlEnable target_0223bb6c
#define DWCi_FNTlDeleteBgLcd target_0224312c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DWCi_BTNlGet();
extern int DWCi_BTNlEnable();
extern int DWCi_BTNlDisable();
extern int target_02229dc8();
extern int DWCi_KBlInit();
extern int DWCi_KBlEnd();
extern int DWCi_KBlGet();
extern int DWCi_KBlSetErase();
extern int DWCi_KBlSetInput();
extern int DWCi_KB10lEnd();
extern int DWCi_KB10lGet();
extern int DWCi_ChangeScene();
extern int DWCi_SetParam_();
extern int DWCi_SetParam2_();
extern int scenesetaplist_input();
extern int scenesetaplist_draw();
extern int scenesetaplist_button();
extern int scenesetedit32_input();
extern int target_022339f8();
extern int sceneseteditaddress_input();
extern int target_0223476c();
extern int target_02234d6c();
extern int DrawConnectionErrorMessage();
extern int DWCi_SBlEnable();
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

int ov030_02231f08_usa_call()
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

int scenesetaplist_procInit()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 29, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 29);
  return DWCi_ChangeScene((int)0x2232448u);
}

int scenesetaplist_procInit2()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x22324acu);
  }
  return result;
}

int scenesetaplist_procScene()
{
  int v0;
  int v1;

  v0 = scenesetaplist_input();
  v1 = scenesetaplist_draw(v0);
  return scenesetaplist_button(v1);
}

int scenesetaplist_endScene()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x2232ab0u);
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
    return DWCi_ChangeScene((int)0x2233520u);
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
    v1 = DWCi_BTNlEnable();
    DWCi_SBlEnable(v1);
    return DWCi_ChangeScene((int)0x22324acu);
  }
  return result;
}

int scenesetedit32_procInit()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x223378cu);
}

int scenesetedit32_procInit1()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
    {
      DWCi_KBlInit();
      target_0223d1e0(20);
      if ( *(u8 *)(*(u32 *)0x2255740u + 41) == 0 )
        DWCi_KBlSetErase(0);
      if ( *(u8 *)(*(u32 *)0x2255740u + 41) == 32 )
        DWCi_KBlSetInput(0);
      return DWCi_ChangeScene((int)0x2233808u);
    }
  }
  return result;
}

int scenesetedit32_procInit2()
{
  int result;

  result = DWCi_KBlGet();
  if ( result != 255 )
    return DWCi_ChangeScene((int)0x2233828u);
  return result;
}

int scenesetedit32_procScene()
{
  int v0;

  v0 = scenesetedit32_input();
  return target_022339f8(v0);
}

void scenesetedit32_draw(void)
{
}

int DWCUtilWepKeyboard_StartClose()
{
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x2233a18u);
}

int scenesetedit32_endScene1()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    DWCi_KBlEnd();
    target_0223d1e0(21);
    return DWCi_ChangeScene((int)0x2233a48u);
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
    return DWCi_ChangeScene((int)0x2234044u);
  }
  return result;
}

int sceneseteditaddress_procInit()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x223430cu);
}

int sceneseteditaddress_procInit2()
{
  int result;

  result = DWCi_KB10lGet();
  if ( result != 31 )
    return DWCi_ChangeScene((int)0x22343b8u);
  return result;
}

int sceneseteditaddress_procScene()
{
  int v0;

  v0 = sceneseteditaddress_input();
  return target_0223476c(v0);
}

void sceneseteditaddress_draw(void)
{
}

int DWCUtilAddressEdit_EndEntry()
{
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x223478cu);
}

int sceneseteditaddress_endScene1()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    DWCi_KB10lEnd();
    target_0223d1e0(21);
    return DWCi_ChangeScene((int)0x22347bcu);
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
    return DWCi_ChangeScene((int)0x2234d0cu);
  }
  return result;
}

int ov030_02234d50_usa_call()
{
  int v0;

  v0 = target_02234d6c();
  DrawConnectionErrorMessage(v0);
  return DWCi_ChangeScene((int)0x2235160u);
}

int ov030_02235160_usa_call()
{
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x2235194u);
}
