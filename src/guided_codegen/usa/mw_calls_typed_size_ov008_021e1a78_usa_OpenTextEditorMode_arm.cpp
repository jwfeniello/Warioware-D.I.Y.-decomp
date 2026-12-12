/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTextEditorMode ov008_021e1a78_usa_OpenTextEditorMode
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define LoadTextEditorTilemaps target_021e2ea0
#define ResetTextEditorState target_0203b330
#define SetTextEditorModeClamped target_0203b2b8
#define OpenTextInputEditorAlt target_0203b390
#define OpenTextEditorField target_0203cd4c
#define PickRandomMessageFromBank29 target_0203a4c8
#define PickRandomMessageFromBank30 target_0203a588
#define PickRandomMessageFromBank31 target_0203a648
#define DrawEditorPromptBackground target_02038ca0
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c34;
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord target_021e5540[];
void LoadTextEditorTilemaps(u8 *), SetControlVisibility(u8 *, int), CloseControlIfOpen(u8 *),
    SetAnimationActive(u8 *, int), ResetTextEditorState(u8 *),
    SetTextEditorModeClamped(u8 *, int), OpenTextInputEditorAlt(u8 *, u8 *),
    OpenTextEditorField(u8 *, int), PickRandomMessageFromBank29(), PickRandomMessageFromBank30(),
    PickRandomMessageFromBank31(), DrawEditorPromptBackground(u8 *, u8 *, int);
}

extern "C" void OpenTextEditorMode(u8 *s) {
  s[0x58] &= ~128;
  LoadTextEditorTilemaps(s);
  SetControlVisibility(s + 152228, 0);
  SetControlVisibility(s + 153916, 0);
  SetControlVisibility(s + 160756, 0);
  SetControlVisibility(s + 173484, 0);
  CloseControlIfOpen(s + 145756);
  CloseControlIfOpen(s + 146124);
  SetControlVisibility(s + 146492, 0);
  SetControlVisibility(s + 146860, 0);
  *(MemberCallbackRecord *)(s + 154096) = gNoCallback;
  *(MemberCallbackRecord *)(s + 154008) = gNoCallback;
  ResetTextEditorState(s + 0x2fb50);
  SetTextEditorModeClamped(s + 0x2fb50, 0);
  u8 *data = *(u8 **)(gSaveManagerHigh + 0xb2c);
  data[0x34] = 0;
  OpenTextInputEditorAlt(s + 0x2fb50, data + 0x1c);
  OpenTextEditorField(s + 0x2fb50, 1);
  SetControlVisibility(s + 0x2fb50, 1);
  MemberCallbackRecord cb0 = target_021e5540[29];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 242048) = cb0;
  MemberCallbackRecord cb1 = target_021e5540[28];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 242056) = cb1;
  CloseControlIfOpen(s + 239488);
  SetAnimationActive(s + 239488, 1);
  CloseControlIfOpen(s + 239856);
  SetAnimationActive(s + 239856, 1);
  CloseControlIfOpen(s + 240224);
  SetAnimationActive(s + 240224, 1);
  switch (target_021a2c34) {
  case 0:
    *(void (**)())(s + 0x3b198) = PickRandomMessageFromBank29;
    break;
  case 1:
    *(void (**)())(s + 0x3b198) = PickRandomMessageFromBank30;
    break;
  case 2:
    *(void (**)())(s + 0x3b198) = PickRandomMessageFromBank31;
    break;
  }
  DrawEditorPromptBackground(s, s + 0x22528,
                  GetMessageString(gMessageBank, target_021a2c34 + 0x3000e));
}
