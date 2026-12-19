/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DoNothing_02034654 main_02034654_usa_call
#define DoNothing_02034658 main_02034658_usa_call
#define GetTempoRatioForPitch main_02034698_usa_call
#define GetTrackPitch main_020346b8_usa
#define ConstructTempoTiming main_020346c0_usa_call
#define InitTempoTiming main_020346e8_usa_body
#define DestructTutorialScript main_020349dc_usa_call
#define DeleteTutorialScript main_02034a10_usa_call
#define LoadScriptMessageBank main_02034acc_usa_call
#define SetCanvasClipRect main_02035e20_usa_body
#define NNS_G2dTextCanvasInit main_0203734c_usa_body
#define LoadResourceAtOffset main_02037c4c_usa_call
#define SetWidgetTextFromTable main_02037c78_usa_call
#define SetPromptTextFromTable main_02037cb4_usa_call
#define AnimatePromptTextFromTable main_02037cf8_usa_call
#define ShowPromptTextFromRecord main_02037d3c_usa_call
#define GetMessageString target_0200c3cc
#define FreeHeapLocked target_0200274c
#define LoadMessageBank target_0200c2e0
#define ShowMessageBarText target_02039324
#define ShowTimedBarText target_0203956c
#define OperatorDelete_02002878 target_02002878
#define GetTempoForPitch target_0203465c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int FreeHeapLocked();
extern int OperatorDelete_02002878();
extern int LoadMessageBank();
extern int GetMessageString();
extern int GetTempoForPitch();
extern int target_020346e8();
extern int ShowMessageBarText();
extern int ShowTimedBarText();
extern int _s32_div_f();

void DoNothing_02034654(void)
{
}

void DoNothing_02034658(void)
{
}

int  GetTempoRatioForPitch(int a1, int a2)
{
  int v2;

  v2 = GetTempoForPitch(a1, a2);
  return (unsigned short)_s32_div_f(v2 << 8, 120);
}

u32 GetTrackPitch(u32 arg0, u32 arg1)
{
    return (arg1 << 6);
}

u32 * ConstructTempoTiming(u32 *a1)
{
  *a1 = 0;
  a1[1] = 0;
  a1[2] = 120;
  target_020346e8(a1, 0);
  return a1;
}

int  InitTempoTiming(int result, int a2)
{
  int v2;

  v2 = 30720;
  *(u32 *)(result + 20) = 30720 * a2;
  *(u32 *)(result + 12) = a2 - 1;
  if ( *(u32 *)result != 0 )
  {
    if ( (*(u32 *)(result + 12) & 1) != 0 )
      v2 = 20480;
    else
      v2 = 40960;
  }
  *(u32 *)(result + 16) = v2;
  *(u8 *)(result + 24) = 0;
  return result;
}

u32 * DestructTutorialScript(u32 *a1)
{
  int v2;

  *a1 = 0x20c1424u;
  v2 = a1[1];
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    a1[1] = 0;
  }
  return a1;
}

u32 * DeleteTutorialScript(u32 *a1)
{
  int v2;

  *a1 = 0x20c1424u;
  v2 = a1[1];
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    a1[1] = 0;
  }
  OperatorDelete_02002878((int)a1);
  return a1;
}

int  LoadScriptMessageBank(int a1)
{
  *(u32 *)(a1 + 220) = 25;
  switch ( *(u32 *)(a1 + 208) )
  {
    case 0:
      *(u32 *)(a1 + 220) = 35;
      break;
    case 1:
      *(u32 *)(a1 + 220) = 36;
      break;
    case 2:
      *(u32 *)(a1 + 220) = 37;
      break;
    case 3:
      *(u32 *)(a1 + 220) = 39;
      break;
    case 4:
    case 5:
      *(u32 *)(a1 + 220) = 38;
      break;
    case 6:
      *(u32 *)(a1 + 220) = 40;
      break;
    case 7:
    case 8:
      *(u32 *)(a1 + 220) = 42;
      break;
    case 9:
      *(u32 *)(a1 + 220) = 44;
      break;
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
      *(u32 *)(a1 + 220) = 43;
      break;
    case 0xE:
      *(u32 *)(a1 + 220) = 45;
      break;
    case 0xF:
      *(u32 *)(a1 + 220) = 46;
      break;
    case 0x10:
      *(u32 *)(a1 + 220) = 47;
      break;
    case 0x11:
      *(u32 *)(a1 + 220) = 49;
      break;
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
      *(u32 *)(a1 + 220) = 48;
      break;
    case 0x16:
      *(u32 *)(a1 + 220) = 50;
      break;
    case 0x17:
      *(u32 *)(a1 + 220) = 51;
      break;
    case 0x18:
    case 0x19:
    case 0x1A:
      *(u32 *)(a1 + 220) = 59;
      break;
    default:
      break;
  }
  LoadMessageBank((int)0x21a2760u, 0x19u);
  return LoadMessageBank((int)0x21a2760u, *(u32 *)(a1 + 220));
}

u32 * SetCanvasClipRect(u32 *result, int a2, int a3, int a4, int a5)
{
  result[6] = a2;
  result[7] = a3;
  result[8] = a4;
  result[9] = a5;
  return result;
}

u32 * NNS_G2dTextCanvasInit(u32 *result, int a2, int a3, int a4, int a5)
{
  *result = a2;
  result[1] = a3;
  result[2] = a4;
  result[3] = a5;
  return result;
}

int  LoadResourceAtOffset(int a1, int a2, int a3)
{
  int result;

  result = GetMessageString((int)0x21a2760u, *(u32 *)(*(u32 *)(a2 + 4) + 16) + a3);
  *(u32 *)(a1 + 9168) = result;
  return result;
}

int  SetWidgetTextFromTable(int result, int a2, int a3)
{
  int v3;
  int v4;
  int v5;

  v3 = *(u32 *)(*(u32 *)(a2 + 4) + 16);
  v4 = result;
  if ( v3 != -1 )
  {
    v5 = GetMessageString((int)0x21a2760u, v3 + a3);
    return ShowMessageBarText(v4, v5);
  }
  return result;
}

int  SetPromptTextFromTable(int result, int a2, int a3)
{
  int v3;
  int v4;
  int v5;

  v3 = *(u32 *)(*(u32 *)(a2 + 4) + 16);
  v4 = result;
  if ( v3 != -1 )
  {
    v5 = GetMessageString((int)0x21a2760u, v3 + a3);
    *(u32 *)(v4 + 9168) = v5;
    return ShowMessageBarText(v4, v5);
  }
  return result;
}

int  AnimatePromptTextFromTable(int result, int a2, int a3, int a4)
{
  int v4;
  int v5;
  int v7;

  v4 = *(u32 *)(*(u32 *)(a2 + 4) + 16);
  v5 = result;
  if ( v4 != -1 )
  {
    v7 = GetMessageString((int)0x21a2760u, v4 + a3);
    return ShowTimedBarText(v5, v7, a4);
  }
  return result;
}

int  ShowPromptTextFromRecord(int result, int a2, int a3)
{
  int v3;
  int v4;
  int v5;

  v3 = *(u32 *)(*(u32 *)(a2 + 4) + 16);
  v4 = result;
  if ( v3 != -1 )
  {
    v5 = GetMessageString((int)0x21a2760u, v3 + a3);
    ShowTimedBarText(v4, v5, 0);
    *(u32 *)(v4 + 9172) = *(u32 *)(v4 + 9168);
    return v4 + 0x2000;
  }
  return result;
}
