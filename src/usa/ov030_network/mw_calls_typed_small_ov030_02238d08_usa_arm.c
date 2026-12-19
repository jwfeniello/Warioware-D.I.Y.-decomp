/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetselectap_procInit ov030_022390e8_usa_call
#define scenesetselectap_procInit2 ov030_02239178_usa_call
#define scenesetselectap_procScene ov030_022391ac_usa_call
#define scenesetselectap_draw ov030_022392b4_usa_call
#define scenesetselectap_procErase1 ov030_02239abc_usa_call
#define scenesetselectway_procInit ov030_02239dc0_usa_call
#define scenesetselectway_procInit2 ov030_02239e50_usa_call
#define scenesetselectway_procScene ov030_02239e78_usa_call
#define scenesetselectway_draw ov030_0223a010_usa_call
#define scenesetselectway_endScene ov030_0223a068_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlEnable target_02229808
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlDisable target_02229820
#define scenesetselectap_input target_022391c0
#define scenesetselectap_button target_022392b8
#define scenesetselectway_input target_02239e8c
#define scenesetselectway_button target_0223a014
#define scenesettestcomp_wait target_0223a9b8
#define DWCi_STEPlGet target_0223d8d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DWCi_BTNlEnd();
extern int DWCi_BTNlGet();
extern int DWCi_BTNlEnable();
extern int DWCi_BTNlDisable();
extern int DWCi_ChangeScene();
extern int scenesetselectap_input();
extern int target_022392b4();
extern int scenesetselectap_button();
extern int scenesetselectway_input();
extern int target_0223a010();
extern int scenesetselectway_button();
extern int target_0223a5f0();
extern int target_0223a5f4();
extern int target_0223a5f8();
extern int target_0223a8b8();
extern int scenesettestcomp_wait();
extern int target_0223d1e0();
extern int DWCi_STEPlGet();
extern int target_0223e7c0();
extern int target_0223e804();
extern int target_0223e818();
extern int target_022429bc();
extern int DWCi_EFFlFade();
extern int target_02242be0();
extern int DWCi_GXlVisible();

int ov030_02238d08_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    DWCi_BTNlEnd();
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 21, 8);
    return DWCi_ChangeScene((int)0x2238d58u);
  }
  return result;
}

int  ov030_02238e24_usa_call(int a1)
{
  int result;
  int v2;

  result = target_0223e804(a1);
  if ( result == 0 )
  {
    v2 = target_0223d1e0(6);
    target_0223e7c0(v2);
    return DWCi_ChangeScene((int)0x2238e50u);
  }
  return result;
}

int  ov030_02238e50_usa_call(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x2238ce8u);
  return result;
}

int scenesetselectap_procInit()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 20, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 20);
  return DWCi_ChangeScene((int)0x223913cu);
}

int scenesetselectap_procInit2()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    result = DWCi_STEPlGet();
    if ( result != 1 )
    {
      DWCi_BTNlEnable();
      return DWCi_ChangeScene((int)0x22391acu);
    }
  }
  return result;
}

int scenesetselectap_procScene()
{
  int v0;
  int v1;

  v0 = scenesetselectap_input();
  v1 = target_022392b4(v0);
  return scenesetselectap_button(v1);
}

void scenesetselectap_draw(void)
{
}

int  scenesetselectap_procErase1(int a1)
{
  int result;

  result = target_0223e818(a1);
  if ( result == 0 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x22391acu);
  }
  return result;
}

int scenesetselectway_procInit()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 20, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 20);
  return DWCi_ChangeScene((int)0x2239e14u);
}

int scenesetselectway_procInit2()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x2239e78u);
  }
  return result;
}

int scenesetselectway_procScene()
{
  int v0;
  int v1;

  v0 = scenesetselectway_input();
  v1 = target_0223a010(v0);
  return scenesetselectway_button(v1);
}

void scenesetselectway_draw(void)
{
}

int scenesetselectway_endScene()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x223a088u);
}

int ov030_0223a5a8_usa_call()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    result = target_022429bc(0);
    if ( result == 0 )
      return DWCi_ChangeScene((int)0x223a5dcu);
  }
  return result;
}

int ov030_0223a5dc_usa_call()
{
  int v0;
  int v1;

  v0 = target_0223a5f0();
  v1 = target_0223a5f4(v0);
  return target_0223a5f8(v1);
}

void ov030_0223a5f0_usa_call(void)
{
}

void ov030_0223a5f4_usa_call(void)
{
}

void ov030_0223a5f8_usa_call(void)
{
}

int ov030_0223a5fc_usa_call()
{
  DWCi_EFFlFade(3, 0, 21, 8);
  return DWCi_ChangeScene((int)0x223a624u);
}

int ov030_0223a624_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x223a648u);
  return result;
}

int ov030_0223a850_usa_call()
{
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x223a884u);
}

int ov030_0223a884_usa_call()
{
  int result;

  result = target_022429bc(0);
  if ( result == 0 )
    return DWCi_ChangeScene((int)0x223a8a8u);
  return result;
}

int ov030_0223a8a8_usa_call()
{
  int v0;

  v0 = scenesettestcomp_wait();
  return target_0223a8b8(v0);
}

void ov030_0223a8b8_usa_call(void)
{
}
