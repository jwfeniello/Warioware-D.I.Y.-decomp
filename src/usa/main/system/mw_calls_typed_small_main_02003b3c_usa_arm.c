/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroyAndReturn_02003b3c main_02003b3c_usa_call
#define SetBg0Control main_02004b64_usa_call
#define SetBg1Control main_02004b98_usa_call
#define SetBg2ControlText main_02004bcc_usa_call
#define SetBg3ControlAffine main_02004bf8_usa_call
#define SetBg2ControlAffine main_02004c24_usa_call
#define SetBg3ControlBitmap main_02004c50_usa_call
#define SetSubBg0Control main_02004c7c_usa_call
#define SetSubBg1Control main_02004cb0_usa_call
#define SetSubBg2ControlText main_02004ce4_usa_call
#define SetSubBg3ControlAffine main_02004d10_usa_call
#define SetSubBg2ControlAffine main_02004d3c_usa_call
#define SetSubBg3ControlBitmap main_02004d68_usa_call
#define DestroyAndReturn_02004de0 main_02004de0_usa_call
#define SetKeyRepeat main_02004f40_usa
#define SetDefaultKeyRepeat main_02004f4c_usa
#define CopyTouchSample main_02004fdc_usa
#define InitTouchInput main_02005024_usa_call
#define DoNothing_0200506c main_0200506c_usa_call
#define IsTouchDown main_020059d8_usa
#define GetInputStateByte811 main_020059e0_usa
#define StartTouchSampling main_02005a70_usa_call
#define StopTouchSampling main_02005ab4_usa_call
#define StopTouchPlayback main_02005b48_usa
#define TP_WaitBusy target_0209b048
#define TP_CheckError target_0209b060
#define ResetScreenSettings target_02003b50
#define ConstructKeyInput target_02004df4
#define TP_Init target_0209a95c
#define TP_GetUserInfo target_0209a9d4
#define TP_SetCalibrateParam target_0209aa68
#define TP_RequestAutoSamplingStartAsync target_0209ab90
#define TP_RequestAutoSamplingStopAsync target_0209ac90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ResetScreenSettings();
extern int ConstructKeyInput();
extern int target_02005a70();
extern int TP_Init();
extern int TP_GetUserInfo();
extern int TP_SetCalibrateParam();
extern int TP_RequestAutoSamplingStartAsync();
extern int TP_RequestAutoSamplingStopAsync();
extern int TP_WaitBusy();
extern int TP_CheckError();

int  DestroyAndReturn_02003b3c(int a1)
{
  ResetScreenSettings();
  return a1;
}

int  SetBg0Control(int a1, int a2, int a3, int a4, int a5)
{
  int result;

  result = *(u16 *)0x4000008u & 0x43 | (a1 << 14) | (a2 << 7) | (a3 << 8) | (4 * a4) | (a5 << 13);
  *(u16 *)0x4000008u = result;
  return result;
}

int  SetBg1Control(int a1, int a2, int a3, int a4, int a5)
{
  int result;

  result = *(u16 *)0x400000au & 0x43 | (a1 << 14) | (a2 << 7) | (a3 << 8) | (4 * a4) | (a5 << 13);
  *(u16 *)0x400000au = result;
  return result;
}

int  SetBg2ControlText(int a1, int a2, int a3, int a4)
{
  int result;

  result = *(u16 *)0x400000cu & 0x43 | (a1 << 14) | (a2 << 7) | (a3 << 8) | (4 * a4);
  *(u16 *)0x400000cu = result;
  return result;
}

int  SetBg3ControlAffine(int a1, int a2, int a3, int a4)
{
  int result;

  result = *(u16 *)0x400000eu & 0x43 | (a1 << 14) | (a3 << 8) | (4 * a4) | (a2 << 13);
  *(u16 *)0x400000eu = result;
  return result;
}

int  SetBg2ControlAffine(int a1, int a2, int a3, int a4)
{
  int result;

  result = *(u16 *)0x400000cu & 0x43 | (a1 << 14) | (a3 << 8) | (4 * a4) | (a2 << 13);
  *(u16 *)0x400000cu = result;
  return result;
}

int  SetBg3ControlBitmap(int a1, int a2, int a3, int a4)
{
  int result;

  result = *(u16 *)0x400000eu & 0x43 | (a1 << 14) | (4 * a4) | (a3 << 8) | (a2 << 13);
  *(u16 *)0x400000eu = result;
  return result;
}

int  SetSubBg0Control(int a1, int a2, int a3, int a4, int a5)
{
  int result;

  result = *(u16 *)0x4001008u & 0x43 | (a1 << 14) | (a2 << 7) | (a3 << 8) | (4 * a4) | (a5 << 13);
  *(u16 *)0x4001008u = result;
  return result;
}

int  SetSubBg1Control(int a1, int a2, int a3, int a4, int a5)
{
  int result;

  result = *(u16 *)0x400100au & 0x43 | (a1 << 14) | (a2 << 7) | (a3 << 8) | (4 * a4) | (a5 << 13);
  *(u16 *)0x400100au = result;
  return result;
}

int  SetSubBg2ControlText(int a1, int a2, int a3, int a4)
{
  int result;

  result = *(u16 *)0x400100cu & 0x43 | (a1 << 14) | (a2 << 7) | (a3 << 8) | (4 * a4);
  *(u16 *)0x400100cu = result;
  return result;
}

int  SetSubBg3ControlAffine(int a1, int a2, int a3, int a4)
{
  int result;

  result = *(u16 *)0x400100eu & 0x43 | (a1 << 14) | (a3 << 8) | (4 * a4) | (a2 << 13);
  *(u16 *)0x400100eu = result;
  return result;
}

int  SetSubBg2ControlAffine(int a1, int a2, int a3, int a4)
{
  int result;

  result = *(u16 *)0x400100cu & 0x43 | (a1 << 14) | (a3 << 8) | (4 * a4) | (a2 << 13);
  *(u16 *)0x400100cu = result;
  return result;
}

int  SetSubBg3ControlBitmap(int a1, int a2, int a3, int a4)
{
  int result;

  result = *(u16 *)0x400100eu & 0x43 | (a1 << 14) | (4 * a4) | (a3 << 8) | (a2 << 13);
  *(u16 *)0x400100eu = result;
  return result;
}

int  DestroyAndReturn_02004de0(int a1)
{
  ConstructKeyInput();
  return a1;
}

void SetKeyRepeat(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg0 + 0x70u) = arg1;
    *(volatile u32 *)(arg0 + 0x74u) = arg2;
}

void SetDefaultKeyRepeat(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x70u) = 0x10u;
    *(volatile u32 *)(arg0 + 0x74u) = 1u;
}

void CopyTouchSample(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u16 *)arg1;
    *(volatile u16 *)arg0 = v0;
    u32 v2 = *(volatile u16 *)(arg1 + 2u);
    *(volatile u16 *)(arg0 + 2u) = v2;
    u32 v4 = *(volatile u16 *)(arg1 + 4u);
    *(volatile u16 *)(arg0 + 4u) = v4;
    u32 v6 = *(volatile u16 *)(arg1 + 6u);
    *(volatile u16 *)(arg0 + 6u) = v6;
}

int  InitTouchInput(int a1)
{
  u8 v3[8];

  TP_Init(a1);
  TP_GetUserInfo(v3);
  TP_SetCalibrateParam(v3);
  target_02005a70(a1);
  *(u8 *)(a1 + 2064) = 0;
  *(u8 *)(a1 + 2065) = 0;
  *(u8 *)(a1 + 2066) = 0;
  *(u32 *)(a1 + 2068) = 0;
  *(u32 *)(a1 + 2072) = 0;
  return 0;
}

void DoNothing_0200506c(void)
{
}

u32 IsTouchDown(u32 arg0)
{
    u32 v0 = *(volatile u8 *)(arg0 + 0x810u);
    return v0;
}

u32 GetInputStateByte811(u32 arg0)
{
    u32 v0 = *(volatile u8 *)(arg0 + 0x811u);
    return v0;
}

int  StartTouchSampling(int a1)
{
  int result;

  result = *(unsigned char *)(a1 + 2067);
  if ( result == 0 )
  {
    TP_RequestAutoSamplingStartAsync(0, 4, a1 + 8, 256);
    TP_WaitBusy(2);
    TP_CheckError(2);
    *(u8 *)(a1 + 2067) = 1;
    return 1;
  }
  return result;
}

int  StopTouchSampling(int a1)
{
  int result;

  result = *(unsigned char *)(a1 + 2067);
  if ( result != 0 )
  {
    TP_RequestAutoSamplingStopAsync();
    TP_WaitBusy(4);
    TP_CheckError(4);
    *(u8 *)(a1 + 2067) = 0;
    return 0;
  }
  return result;
}

void StopTouchPlayback(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x814u) = 0u;
}
