/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_KB10lEnd ov030_0222c578_usa_call
#define DWCi_KB10lGet ov030_0222c5ac_usa
#define DWCi_KB10lSetErase ov030_0222c5c0_usa
#define DWCi_KB10lSetInput ov030_0222c5d4_usa
#define DWCi_KB10lSetShift ov030_0222c5e8_usa
#define keyboard10_taskMain ov030_0222c89c_usa_call
#define main_procEnd ov030_0222ddd0_usa_call
#define move_taskEnd ov030_0222e16c_usa_call
#define DWCi_MOVlChangeCallback ov030_0222e1c4_usa_body
#define DWCi_MOVlGetChild ov030_0222e1e8_usa
#define scenemenu_procInit ov030_0222eaf4_usa_call
#define scenemenu_procInit2 ov030_0222eb84_usa_call
#define scenemenu_procScene ov030_0222ebac_usa_call
#define scenemenu_draw ov030_0222ecec_usa_call
#define scenemenu_endScene ov030_0222ed40_usa_call
#define scenemenu_endScene1 ov030_0222ed60_usa_call
#define DWCi_EFFlFade target_022429e0
#define DWCi_ChangeScene target_0222de28
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlSet target_022297a8
#define DWCi_BTNlEnable target_02229808
#define GX_DispOff target_0208fd44
#define PM_SetLCDPower target_0209c234
#define DWCi_BTNlDisable target_02229820
#define keyboard10_touchTriger target_0222c8b4
#define keyboard10_touchRelease target_0222ca90
#define keyboard10_touch target_0222cc60
#define keyboard10_key target_0222ce9c
#define scenemenu_input target_0222ebc0
#define scenemenu_button target_0222ecf0
#define DWCi_MOVFinalize target_02240f24
#define DWCi_ARClEnd target_02241e3c
#define DWCi_ARClRelease target_02242078
#define DWCi_CELLlEnd target_022421d8
#define DWCi_CELLlDelete target_02242388
#define DWCi_FNTlEnd target_02242d74
#define DWCi_IPTlEnd target_022439d4
#define DWCi_ITRlEnd target_0224415c
#define DWCi_OBJlEnd target_02244374
#define DWCi_TSKlEnd target_02244a88
#define DWCi_TSKlChangeFunc target_02244c20
#define DWCi_TSKlDelete target_02244c28
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int GX_DispOff();
extern int PM_SetLCDPower();
extern int DWCi_BTNlGet();
extern int DWCi_BTNlSet();
extern int DWCi_BTNlEnable();
extern int DWCi_BTNlDisable();
extern int keyboard10_touchTriger();
extern int keyboard10_touchRelease();
extern int keyboard10_touch();
extern int keyboard10_key();
extern int DWCi_ChangeScene();
extern int scenemenu_input();
extern int target_0222ecec();
extern int scenemenu_button();
extern int target_0222f098();
extern int target_0222f0d0();
extern int target_0222f0d4();
extern int target_0223d1b4();
extern int DWCi_MOVFinalize();
extern int DWCi_ARClEnd();
extern int DWCi_ARClRelease();
extern int DWCi_CELLlEnd();
extern int DWCi_CELLlDelete();
extern int target_022428b0();
extern int target_022429a8();
extern int target_022429bc();
extern int DWCi_EFFlFade();
extern int target_02242be0();
extern int DWCi_FNTlEnd();
extern int DWCi_GXlVisible();
extern int target_02243844();
extern int DWCi_IPTlEnd();
extern int target_02243cbc();
extern int DWCi_ITRlEnd();
extern int DWCi_OBJlEnd();
extern int target_022447c4();
extern int target_02244964();
extern int DWCi_TSKlEnd();
extern int DWCi_TSKlChangeFunc();
extern int DWCi_TSKlDelete();

int DWCi_KB10lEnd()
{
  DWCi_CELLlDelete(*(u32 *)(*(u32 *)0x22556c0u + 88));
  return DWCi_TSKlChangeFunc(*(u32 *)(*(u32 *)0x22556c0u + 92), 0x222d498u);
}

u32 DWCi_KB10lGet(void)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x60u);
    return v1;
}

void DWCi_KB10lSetErase(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    *(volatile u8 *)(v0 + 0x66u) = arg0;
}

void DWCi_KB10lSetInput(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    *(volatile u8 *)(v0 + 0x67u) = arg0;
}

void DWCi_KB10lSetShift(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    *(volatile u8 *)(v0 + 0x68u) = arg0;
}

int keyboard10_taskMain()
{
  int v0;
  int v1;
  int v2;

  v0 = keyboard10_touchTriger();
  v1 = keyboard10_touchRelease(v0);
  v2 = keyboard10_touch(v1);
  return keyboard10_key(v2);
}

int main_procEnd()
{
  int v0;
  int v1;
  int v2;
  int v3;
  int v4;
  int v5;
  int v6;
  int v7;
  int v8;
  int v9;
  int v10;

  GX_DispOff();
  *(u32 *)0x4001000u &= ~0x10000u;
  target_02244964();
  v0 = PM_SetLCDPower(1);
  v1 = DWCi_IPTlEnd(v0);
  v2 = DWCi_ITRlEnd(v1);
  v3 = target_0223d1b4(v2);
  v4 = DWCi_CELLlEnd(v3);
  v5 = DWCi_OBJlEnd(v4);
  v6 = DWCi_FNTlEnd(v5);
  v7 = target_022429a8(v6);
  v8 = DWCi_ARClEnd(v7);
  v9 = DWCi_TSKlEnd(v8);
  v10 = target_02243844(v9);
  return target_022447c4(v10);
}

u32 ov030_0222deb0_usa(void)
{
    u32 v0 = *(volatile u8 *)0x22556ccu;
    return v0;
}

int  ov030_0222dff0_usa_call(int a1)
{
  DWCi_ARClRelease(*(u32 *)(a1 + 8));
  return target_022428b0(*(u32 *)(*(u32 *)0x22556ecu + 96), a1);
}

int  move_taskEnd(int a1)
{
  int result;

  result = DWCi_MOVFinalize();
  if ( result != 0 )
  {
    *(u8 *)(*(u32 *)0x22556f0u + 123553) = 1;
    return DWCi_TSKlDelete(0, a1);
  }
  return result;
}

void DWCi_MOVlChangeCallback(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556f0u;
    *(volatile u32 *)((v0 + 0x1e000u) + 0x298u) = arg0;
}

u32 DWCi_MOVlGetChild(void)
{
    u32 v0 = *(volatile u32 *)0x22556f0u;
    return ((v0 + 0x2280u) + 0x1c000u);
}

int ov030_0222e64c_usa_call()
{
  DWCi_EFFlFade(3, 1, 63, 20);
  DWCi_EFFlFade(3, 0, 63, 20);
  return DWCi_ChangeScene((int)0x222e688u);
}

int ov030_0222e8dc_usa_call()
{
  DWCi_EFFlFade(2, 1, 2, 20);
  DWCi_EFFlFade(2, 0, 2, 20);
  return DWCi_ChangeScene((int)0x222e918u);
}

int scenemenu_procInit()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 20, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 20);
  return DWCi_ChangeScene((int)0x222eb48u);
}

int scenemenu_procInit2()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x222ebacu);
  }
  return result;
}

int scenemenu_procScene()
{
  int v0;
  int v1;

  v0 = scenemenu_input();
  v1 = target_0222ecec(v0);
  return scenemenu_button(v1);
}

void scenemenu_draw(void)
{
}

int scenemenu_endScene()
{
  DWCi_BTNlDisable();
  target_02242be0(8);
  return DWCi_ChangeScene((int)0x222ed60u);
}

int scenemenu_endScene1()
{
  int result;

  result = target_022429bc(1);
  if ( result == 0 )
  {
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 22, 8);
    return DWCi_ChangeScene((int)0x222edacu);
  }
  return result;
}

int ov030_0222efcc_usa_call()
{
  DWCi_EFFlFade(2, 1, 1, 8);
  DWCi_EFFlFade(2, 0, 21, 8);
  DWCi_GXlVisible(1, 1);
  DWCi_GXlVisible(0, 21);
  return DWCi_ChangeScene((int)0x222f020u);
}

int ov030_0222f05c_usa_call()
{
  int result;

  result = DWCi_BTNlGet();
  if ( result != -2 )
  {
    DWCi_BTNlEnable();
    return DWCi_ChangeScene((int)0x222f084u);
  }
  return result;
}

int ov030_0222f084_usa_call()
{
  int v0;
  int v1;

  v0 = target_0222f098();
  v1 = target_0222f0d0(v0);
  return target_0222f0d4(v1);
}

int ov030_0222f098_usa_call()
{
  int result;

  if ( target_02243cbc(1) != 0 )
    DWCi_BTNlSet(1);
  result = target_02243cbc(2);
  if ( result != 0 )
    return DWCi_BTNlSet(0);
  return result;
}
