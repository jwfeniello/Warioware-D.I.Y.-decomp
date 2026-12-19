/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeEditorBuffers main_020167d0_usa_call
#define InitTileLayer main_0201683c_usa_body
#define SetTileLayer main_02016854_usa_body
#define InitHelpText main_02016fac_usa_body
#define RestartHelpText main_02017330_usa_call
#define SetHelpTextAndRestart main_020176ac_usa_call
#define ConstructMic main_020176e8_usa_body
#define DestructMic main_02017718_usa_call
#define DeleteMic main_02017738_usa_call
#define FreeSampleBuffer main_02017828_usa_call
#define SetMicAmpSetting main_02017858_usa_call
#define InvalidateAndCopySamples main_02017a84_usa_call
#define ResetPitchDetector main_02017b60_usa_call
#define PushRingBufferByte main_02017ef0_usa_body
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define StopMicSampling target_020178dc
#define ReturnZero_02093934 target_02093934
#define DC_InvalidateRange target_02093df0
#define Copy32 target_02095540
#define MI_CpuFill8 target_0209561c
#define SendWmCommand11 target_0209bc68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int FreeHeapLocked();
extern int OperatorDelete_02002878();
extern int target_02017330();
extern int target_02017828();
extern int StopMicSampling();
extern int ReturnZero_02093934();
extern int DC_InvalidateRange();
extern int Copy32();
extern int MI_CpuFill8();
extern int SendWmCommand11();

int  FreeEditorBuffers(u32 *a1)
{
  int v2;
  int v3;
  int v4;
  int result;

  v2 = a1[27];
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    a1[27] = 0;
  }
  v3 = a1[28];
  if ( v3 != 0 )
  {
    FreeHeapLocked(v3);
    a1[28] = 0;
  }
  v4 = a1[25];
  if ( v4 != 0 )
  {
    FreeHeapLocked(v4);
    a1[25] = 0;
  }
  result = a1[26];
  if ( result != 0 )
  {
    FreeHeapLocked(result);
    a1[26] = 0;
    return 0;
  }
  return result;
}

int  InitTileLayer(int result)
{
  *(u32 *)result = 0;
  *(u32 *)(result + 4) = 20;
  *(u16 *)(result + 8) = 0;
  return result;
}

int  SetTileLayer(int result, int a2, int a3, short a4)
{
  *(u32 *)result = a2;
  *(u32 *)(result + 4) = a3;
  *(u16 *)(result + 8) = a4;
  return result;
}

void InitHelpText(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 0x30u) = 0u;
    *(volatile u32 *)(arg0 + 0x34u) = 0u;
    *(volatile u32 *)(arg0 + 0x38u) = 1u;
    *(volatile u32 *)(arg0 + 0x3cu) = 1u;
    *(volatile u32 *)(arg0 + 0x40u) = 0u;
    *(volatile u32 *)(arg0 + 0x44u) = 0u;
    *(volatile u32 *)(arg0 + 0x48u) = 0u;
    *(volatile u32 *)(arg0 + 0x4cu) = 0u;
    *(volatile u8 *)(arg0 + 0x51u) = 0u;
    *(volatile u8 *)(arg0 + 0x50u) = 1u;
}

int  RestartHelpText(int a1)
{
  (*(void ( **)(int, int))(*(u32 *)(a1 + 28) + 4))(a1 + 8, 1);
  *(u32 *)(a1 + 52) = 256;
  *(u32 *)(a1 + 72) = 0;
  *(u32 *)(a1 + 48) = 0;
  *(u8 *)(a1 + 81) = 0;
  *(u32 *)(a1 + 56) = 2;
  return 2;
}

int  SetHelpTextAndRestart(int a1, int a2)
{
  int result;

  result = target_02017330(a1);
  *(u32 *)(a1 + 64) = a2;
  return result;
}

void ConstructMic(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c0904u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 1u;
    u32 v4 = *(volatile u8 *)(arg0 + 0x2cu);
    *(volatile u8 *)(arg0 + 0x2cu) = (v4 & ~1u);
}

u32 * DestructMic(u32 *a1)
{
  *a1 = 0x20c0904u;
  target_02017828();
  return a1;
}

u32 * DeleteMic(u32 *a1)
{
  *a1 = 0x20c0904u;
  target_02017828();
  OperatorDelete_02002878((int)a1);
  return a1;
}

int  FreeSampleBuffer(int a1)
{
  int v2;

  StopMicSampling();
  v2 = *(u32 *)(a1 + 4);
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    *(u32 *)(a1 + 4) = 0;
  }
  *(u32 *)(a1 + 8) = 0;
  return 0;
}

int  SetMicAmpSetting(int result, int a2)
{
  if ( *(u32 *)(result + 12) != a2 )
  {
    *(u32 *)(result + 12) = a2;
    result = ReturnZero_02093934();
    if ( result == 0 )
      return SendWmCommand11(a2);
  }
  return result;
}

int  InvalidateAndCopySamples(int result, int a2, int a3)
{
  int v4;

  v4 = result;
  if ( a3 != 0 )
  {
    DC_InvalidateRange(result, a3);
    return Copy32(v4, a2, a3);
  }
  return result;
}

int  ResetPitchDetector(u32 *a1)
{
  MI_CpuFill8(a1 + 865, 0, 512);
  a1[993] = 0;
  a1[994] = 0;
  a1[995] = 0;
  a1[996] = 0;
  a1[998] = 0;
  a1[997] = 0;
  return 0;
}

int  PushRingBufferByte(int result, char a2)
{
  int v2;
  int v3;

  *(u8 *)(result + *(u32 *)(result + 36)) = a2;
  v2 = *(u32 *)(result + 36) + 1;
  *(u32 *)(result + 36) = v2;
  if ( v2 >= 32 )
    *(u32 *)(result + 36) = 0;
  v3 = *(u32 *)(result + 32);
  if ( v3 < 32 )
    *(u32 *)(result + 32) = v3 + 1;
  return result;
}
