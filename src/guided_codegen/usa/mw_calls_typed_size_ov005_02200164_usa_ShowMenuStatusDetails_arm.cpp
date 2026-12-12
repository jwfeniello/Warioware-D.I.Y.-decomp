/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuStatusDetails ov005_02200164_usa_ShowMenuStatusDetails
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define gNoCallback target_020bfc00
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31B4 target_02026514
#define Transfer_GetWord31B0 target_02026504
#define Transfer_GetWord31BC target_02026524
#define IsTransferStatus3Or5 target_02200328
#define SetTransferPromptCallback target_021fc004
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define snprintf target_020ab05c
#define ShowTransferErrorIndicator target_021fb020
#define ClearTransferContextFlags target_022003f0
#define PlaySoundEffectAlt target_02005bb0
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define ConfigurePromptWindow_02038514 target_02038514
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    PlaySoundEffect(u8 *, int), RequestTransferChannelItem(u8 *, u8),
    QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
extern "C" {
int GetTransferContext_020263b8(), Transfer_GetWord31B4(int), Transfer_GetWord31B0(int),
    Transfer_GetWord31BC(int), IsTransferStatus3Or5(int);
extern u8 target_02208450[], target_022082b0[];
void SetTransferPromptCallback(u8 *, int, MemberCallbackRecord), InitTextStringBuffer(u8 *),
    FreeTextStringBuffer(u8 *), SetMessageArg(u8 *, int, u8 *),
    ExpandTextMarkers(u8 *, int), snprintf(u8 *, int, u8 *, ...),
    ShowTransferErrorIndicator(u8 *), ClearTransferContextFlags(u8 *), PlaySoundEffectAlt(u8 *, int);
}

extern "C" void
ShowMenuStatusDetails(u8 *s, MemberCallbackRecord action) {
  int state = GetTransferContext_020263b8();
  SetTransferPromptCallback(s, 0, gNoCallback);
  int code = Transfer_GetWord31B4(state);
  u8 msg[76];
  InitTextStringBuffer(msg);
  int modal = IsTransferStatus3Or5(Transfer_GetWord31B0(state));
  if (code) {
    u8 digits[16];
    snprintf(digits, 16, target_02208450, code);
    digits[15] = 0;
    SetMessageArg(msg, 6, digits);
    ExpandTextMarkers(msg, GetMessageString(gMessageBank, 0x7006d));
    SetMessageArg(s + 0x28cc8, 0, *(u8 **)(msg + 4));
  } else
    SetMessageArg(s + 0x28cc8, 0, target_022082b0);
  ExpandTextMarkers(
      s + 0x28cc8,
      GetMessageString(gMessageBank, 0x7005d + Transfer_GetWord31BC(state)));
  int message = *(int *)(s + 0x28ccc);
  u8 *window = modal ? 0 : s + 0x28610;
  u8 *style = s + 0x28b60;
  ShowTransferMenuPrompt(s, message, window, style);
  if (modal)
    ConfigurePromptWindow_020386ec(s, 0, gNoCallback);
  else {
    MemberCallbackRecord cb = action;
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(s, cb, gNoCallback);
  }
  FreeTextStringBuffer(msg);
  ShowTransferErrorIndicator(s);
  ClearTransferContextFlags(s);
  PlaySoundEffectAlt(s + 0x4bb80, 15);
}
