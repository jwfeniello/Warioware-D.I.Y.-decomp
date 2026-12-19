/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_BTNlGet ov030_02229794_usa
#define DWCi_BTNlSetForce ov030_022297c8_usa
#define DWCi_BTNlEnable ov030_02229808_usa
#define DWCi_BTNlDisable ov030_02229820_usa
#define DWCi_CMNlMsgDraw ov030_02229f28_usa_call
#define DWCi_KBlEnd ov030_0222a8f4_usa_call
#define DWCi_KBlGet ov030_0222a928_usa
#define DWCi_KBlSetErase ov030_0222a93c_usa
#define DWCi_KBlSetInput ov030_0222a950_usa
#define keyboard_taskMain ov030_0222ac5c_usa_call
#define keyboard_pushCaps ov030_0222b144_usa_call
#define keyboard_pushShift ov030_0222b174_usa_call
#define DWCi_HLlLoad target_0222a320
#define keyboard_changePage target_0222b8a8
#define LoadBgScreenDataB target_02091b44
#define DC_FlushRange target_02093e28
#define DWCi_CMNlFontFlag target_0222a058
#define DWCi_FOCUSlDelete target_0222a254
#define keyboard_touchTriger target_0222ac74
#define keyboard_touchRelease target_0222ae5c
#define keyboard_touch target_0222b1a4
#define keyboard_key target_0222b3fc
#define DWCi_MSGlGet target_0222e01c
#define DWCi_CELLlDelete target_02242388
#define DWCi_FNTlFormBgEx target_02242ec8
#define DWCi_FNTlDrawRect target_022432e8
#define DWCi_TSKlChangeFunc target_02244c20
#define DWCi_TSKlDelete target_02244c28
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int LoadBgScreenDataB();
extern int DC_FlushRange();
extern int DWCi_CMNlFontFlag();
extern int DWCi_FOCUSlDelete();
extern int DWCi_HLlLoad();
extern int keyboard_touchTriger();
extern int keyboard_touchRelease();
extern int keyboard_touch();
extern int keyboard_key();
extern int keyboard_changePage();
extern int DWCi_MSGlGet();
extern int target_0223c5d8();
extern int target_0223d1e0();
extern int DWCi_CELLlDelete();
extern int DWCi_FNTlFormBgEx();
extern int DWCi_FNTlDrawRect();
extern int target_02243454();
extern int target_022438b4();
extern int target_022438d8();
extern int DWCi_TSKlChangeFunc();
extern int DWCi_TSKlDelete();

u32 DWCi_BTNlGet(void)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    u32 v1 = *(volatile s8 *)(v0 + 0x16u);
    return v1;
}

void DWCi_BTNlSetForce(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    *(volatile u8 *)(v0 + 0x16u) = arg0;
}

u32 DWCi_BTNlEnable(void)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    *(volatile u8 *)(v0 + 0x18u) = 0u;
    return v0;
}

u32 DWCi_BTNlDisable(void)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    *(volatile u8 *)(v0 + 0x18u) = 1u;
    return v0;
}

u32 ov030_02229ce0_usa(void)
{
    *(volatile u8 *)0x225566cu = 0u;
    return 0x225566cu;
}

int  DWCi_CMNlMsgDraw(int a1)
{
  int v2;
  int v3;
  int v4;

  v2 = DWCi_FNTlFormBgEx(0, 0);
  v3 = DWCi_MSGlGet(*(u32 *)0x22556f8u, a1);
  v4 = DWCi_CMNlFontFlag();
  DWCi_FNTlDrawRect(v2, 13, 40, 230, 112, 2, v4, v3);
  return target_02243454(v2);
}

int ov030_0222a070_usa_call()
{
  int result;

  result = target_022438b4(16, 4);
  *(u32 *)0x22556b0u = result;
  return result;
}

int ov030_0222a090_usa_call()
{
  DWCi_FOCUSlDelete();
  return target_022438d8(0x22556b0u);
}

int ov030_0222a37c_usa_call()
{
  int v0;

  v0 = target_0223c5d8();
  return DWCi_HLlLoad(*(unsigned char *)(v0 + 244) + 5);
}

int ov030_0222a394_usa_call()
{
  int v0;

  v0 = target_0223c5d8();
  return DWCi_HLlLoad(*(unsigned char *)(v0 + 244) + 2);
}

int  ov030_0222a3ac_usa_call(int a1)
{
  DC_FlushRange(*(u32 *)0x22556b4u, 192);
  LoadBgScreenDataB(*(u32 *)0x22556b4u, 0, 192);
  return DWCi_TSKlDelete(1, a1);
}

int DWCi_KBlEnd()
{
  DWCi_CELLlDelete(*(u32 *)(*(u32 *)0x22556bcu + 276));
  return DWCi_TSKlChangeFunc(*(u32 *)(*(u32 *)0x22556bcu + 280), 0x222bf08u);
}

u32 DWCi_KBlGet(void)
{
    u32 v0 = *(volatile u32 *)0x22556bcu;
    u32 v1 = *(volatile u8 *)(v0 + 0x11cu);
    return v1;
}

void DWCi_KBlSetErase(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556bcu;
    *(volatile u8 *)(v0 + 0x123u) = arg0;
}

void DWCi_KBlSetInput(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556bcu;
    *(volatile u8 *)(v0 + 0x124u) = arg0;
}

int keyboard_taskMain()
{
  int v0;
  int v1;
  int v2;

  v0 = keyboard_touchTriger();
  v1 = keyboard_touchRelease(v0);
  v2 = keyboard_touch(v1);
  return keyboard_key(v2);
}

int keyboard_pushCaps()
{
  int v0;

  if ( *(u8 *)(*(u32 *)0x22556bcu + 285) == 2 )
    v0 = 0;
  else
    v0 = 2;
  keyboard_changePage(v0);
  return target_0223d1e0(1);
}

int keyboard_pushShift()
{
  keyboard_changePage(*(unsigned char *)(*(u32 *)0x22556bcu + 285) != 1);
  return target_0223d1e0(1);
}
