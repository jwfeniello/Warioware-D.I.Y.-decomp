/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneRecordMessage ov016_021e242c_usa_ShowSceneRecordMessage
#define gMessageBank target_021a2760
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define gEditLock target_021a2c24
#define gNoCallback target_020bfc00
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define SetMessageArg target_0200c250
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_020386ec target_020386ec
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define sprintf target_020ab084
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int gEditLock, target_021a2c90, target_021cb86c[];
extern u8 gMessageBank[], target_021e61a4[];
extern MemberCallbackRecord target_021e53f0[], gNoCallback;
void InitTextStringBuffer(u8 *), FreeTextStringBuffer(u8 *),
    ExpandTextMarkers(u8 *, const u8 *), SetMessageArg(u8 *, int, u8 *),
    SizePromptToText(u8 *, u8 *, u8 *, int, int, int, int, int),
    ConfigurePromptWindow_020386ec(u8 *, int, MemberCallbackRecord),
    SetControlVisibility(u8 *, int), RestartControlAnimation(u8 *, int);
const u8 *GetMessageString(u8 *, int);
int sprintf(u8 *, const u8 *, ...);
}

extern "C" void ShowSceneRecordMessage(u8 *s) {
  u8 text[76];
  InitTextStringBuffer(text);
  switch (gEditLock) {
  case 0:
  case 3:
    ExpandTextMarkers(
        text, GetMessageString(gMessageBank, 0x90000 + target_021a2c90));
    break;
  case 2: {
    u8 number[8];
    sprintf(number, target_021e61a4,
                    target_021cb86c[target_021a2c90] + 1);
    SetMessageArg(text, 6, number);
    ExpandTextMarkers(text, GetMessageString(gMessageBank, 0x90003));
    break;
  }
  }
  SizePromptToText(s, s + 0x2614, *(u8 **)(text + 4), 0x300, 1, 11, 12, 0);
  ConfigurePromptWindow_020386ec(s, 0, gNoCallback);
  SetControlVisibility(s + 0x9058, 1);
  *(int *)(s + 0x9064) = 0;
  RestartControlAnimation(s + 0x9058, 300);
  {
    MemberCallbackRecord action = target_021e53f0[2];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x90b4) = action;
  }
  {
    MemberCallbackRecord action = target_021e53f0[28];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x910c) = action;
  }
  FreeTextStringBuffer(text);
}
