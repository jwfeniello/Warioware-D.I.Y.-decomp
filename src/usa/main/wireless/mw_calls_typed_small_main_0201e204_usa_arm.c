/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountActiveChannels main_0201e204_usa_call
#define ResetChannelPacketState main_0201e9c0_usa_body
#define ResetChannelState main_0201eb10_usa_call
#define ResetChannelEntry main_0201eb48_usa_call
#define PollChannelReadyState main_0201efdc_usa_call
#define CheckWirelessStatusStep main_0201f540_usa_call
#define ChannelStepState1A main_0201f574_usa_call
#define ChannelStepState1B main_0201f5a8_usa_call
#define ChannelStepState1C main_0201f5dc_usa_call
#define ChannelStepState1D main_0201f610_usa_call
#define ChannelStepState5A main_0201f80c_usa_call
#define StartChannelStepState5 main_0201f948_usa_call
#define ChannelStepState5B main_0201fa38_usa_call
#define ReturnZero_0201fa6c main_0201fa6c_usa
#define RequestChannelStateOrFail main_0201fa74_usa_call
#define ReturnZero_0201fab0 main_0201fab0_usa_call
#define ChannelStepState5C main_0201fab8_usa_call
#define ChannelStepState5D main_0201faec_usa_call
#define ChannelStepState5E main_0201fba0_usa_call
#define OnChannelStepResult main_0201fbf0_usa_call
#define RaiseMpError target_0201ef74
#define ResetChannelSlots target_0201a040
#define ClearMpConnections target_0201e980
#define WM_EndMP target_0209fa44
#define ResetChannelFlags target_0201ea30
#define GetChannelSlotState target_0201f214
#define WM_Finish target_0209dff0
#define CallWithZeroFlag target_0209ee5c
#define SendWmCommand4 target_0209eed0
#define SendWmCommand5 target_0209ef10
#define SendWmCommand6 target_0209ef50
#define WirelessStartWithCallback target_0209f018
#define WM_SetParentParameter target_0209f090
#define CallWithOneFlag target_0209f218
#define SendWmCommand9 target_0209f228
#define SendWmCommand11_0209f4a4 target_0209f4a4
#define WM_Disconnect target_0209f5b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ResetChannelSlots();
extern int ClearMpConnections();
extern int target_0201e9c0();
extern int ResetChannelFlags();
extern int RaiseMpError();
extern int GetChannelSlotState();
extern int WM_Finish();
extern int CallWithZeroFlag();
extern int SendWmCommand4();
extern int SendWmCommand5();
extern int SendWmCommand6();
extern int WirelessStartWithCallback();
extern int WM_SetParentParameter();
extern int CallWithOneFlag();
extern int SendWmCommand9();
extern int SendWmCommand11_0209f4a4();
extern int WM_Disconnect();
extern int WM_EndMP();

int  CountActiveChannels(int a1)
{
  int v1;
  unsigned int i;
  int v4;

  v1 = 0;
  for ( i = 0; i < 0x10; ++i )
  {
    v4 = GetChannelSlotState(a1, i);
    if ( v4 != 0 )
      ++v1;
  }
  return v1;
}

u32 ResetChannelPacketState(u32 arg0)
{
    u32 v0 = *(volatile u32 *)((arg0 + 0x1000u) + 0xa5cu);
    *(volatile u32 *)v0 = 0u;
    *(volatile u16 *)(v0 + 4u) = 0u;
    *(volatile u32 *)(v0 + 8u) = 0u;
    *(volatile u16 *)(v0 + 0xcu) = 0u;
    *(volatile u16 *)(v0 + 0xeu) = 0u;
    *(volatile u16 *)(v0 + 0x10u) = 0u;
    *(volatile u16 *)(v0 + 0x12u) = 0u;
    *(volatile u16 *)(v0 + 0x14u) = 0u;
    *(volatile u16 *)(v0 + 0x18u) = 0u;
    *(volatile u16 *)(v0 + 0x32u) = 0u;
    *(volatile u16 *)(v0 + 0x34u) = 0u;
    *(volatile u16 *)(v0 + 0x36u) = 0u;
    u32 v13 = *(volatile u8 *)((arg0 + 0x1000u) + 0xa60u);
    *(volatile u8 *)((arg0 + 0x1000u) + 0xa61u) = v13;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xa62u) = 0u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb44u) = 1u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb45u) = 0u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb46u) = 0u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb47u) = 0u;
    *(volatile u16 *)((arg0 + 0x1b00u) + 0x48u) = 0u;
    *(volatile u16 *)((arg0 + 0x1b00u) + 0x4au) = 0u;
    *(volatile u8 *)((arg0 + 0x1000u) + 0xb4cu) = 0u;
    return (arg0 + 0x1b00u);
}

int  ResetChannelState(int a1)
{
  *(u8 *)(a1 + 6088) = -1;
  *(u8 *)(a1 + 6089) = -1;
  ClearMpConnections(a1);
  ResetChannelSlots(*(u32 *)(a1 + 5968));
  *(u8 *)(a1 + 9154) = 1;
  return a1 + 0x2000;
}

int  ResetChannelEntry(int a1)
{
  *(u8 *)(a1 + 6088) = -1;
  *(u8 *)(a1 + 6089) = -1;
  ClearMpConnections(a1);
  target_0201e9c0(a1);
  ResetChannelFlags((u8 *)a1);
  ResetChannelSlots(*(u32 *)(a1 + 5968));
  *(u8 *)(a1 + 9154) = 0;
  return a1 + 0x2000;
}

int  PollChannelReadyState(int a1)
{
  int result;

  result = *(unsigned char *)(a1 + 9169);
  if ( result == 0 )
  {
    if ( WirelessStartWithCallback(0x201fbd4u) == 2 )
    {
      *(u8 *)(a1 + 9169) = 1;
      return a1 + 0x2000;
    }
    else
    {
      return RaiseMpError(a1, 1);
    }
  }
  return result;
}

int  CheckWirelessStatusStep(int a1)
{
  if ( WM_Finish() != 0 )
  {
    RaiseMpError(a1, 1);
    return 2;
  }
  else
  {
    *(u8 *)(a1 + 9152) = 0;
    return 0;
  }
}

int  ChannelStepState1A(int a1)
{
  if ( CallWithZeroFlag(0x201ff84u) == 2 )
    return 1;
  RaiseMpError(a1, 1);
  return 2;
}

int  ChannelStepState1B(int a1)
{
  if ( SendWmCommand4(0x201ffd8u) == 2 )
    return 1;
  RaiseMpError(a1, 1);
  return 2;
}

int  ChannelStepState1C(int a1)
{
  if ( SendWmCommand5(0x202002cu) == 2 )
    return 1;
  RaiseMpError(a1, 1);
  return 2;
}

int  ChannelStepState1D(int a1)
{
  if ( SendWmCommand6(0x20200b0u) == 2 )
    return 1;
  RaiseMpError(a1, 1);
  return 2;
}

int  ChannelStepState5A(int a1)
{
  if ( SendWmCommand11_0209f4a4(0x20202e0u) == 2 )
    return 1;
  RaiseMpError(a1, 5);
  return 2;
}

int  StartChannelStepState5(int a1)
{
  if ( WM_Disconnect(0x20205f4u, 0) == 2 )
    return 1;
  RaiseMpError(a1, 5);
  return 2;
}

int  ChannelStepState5B(int a1)
{
  if ( WM_EndMP(0x20205a0u) == 2 )
    return 1;
  RaiseMpError(a1, 5);
  return 2;
}

u32 ReturnZero_0201fa6c(void)
{
    return 0u;
}

int  RequestChannelStateOrFail(int a1)
{
  if ( WM_SetParentParameter(0x2020648u, *(u32 *)(a1 + 6748)) == 2 )
    return 1;
  RaiseMpError(a1, 5);
  return 2;
}

u32 ReturnZero_0201fab0(void)
{
    return 0u;
}

int  ChannelStepState5C(int a1)
{
  if ( CallWithOneFlag(0x202069cu) == 2 )
    return 1;
  RaiseMpError(a1, 5);
  return 2;
}

int  ChannelStepState5D(int a1)
{
  if ( SendWmCommand9(0x2020790u) == 2 )
    return 1;
  RaiseMpError(a1, 5);
  return 2;
}

int  ChannelStepState5E(int a1)
{
  if ( WM_EndMP(0x2020874u) == 2 )
    return 1;
  RaiseMpError(a1, 5);
  return 2;
}

int  OnChannelStepResult(int result, int a2)
{
  int v2;
  int v3;

  v2 = *(unsigned short *)(a2 + 2);
  v3 = result;
  *(u8 *)(result + 9170) = 1;
  if ( v2 != 0 )
  {
    RaiseMpError(result, 1);
    *(u8 *)(v3 + 9171) = 1;
    return v3 + 0x2000;
  }
  return result;
}
