/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneTextOptions_021fdd7c ov005_021fdd7c_usa_OpenSceneTextOptions
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define StartTransferPromptAction target_021fc26c
#define ConfigureTransferPrompt target_021fff34
#define SetTransferDialogText target_021fc71c
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptActions_02038290 target_02038290
#define RegisterTransferChannelItem target_021e9e20
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_02204fa0[], target_02205640, gNoCallback;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void StartTransferPromptAction(u8 *, CB), ConfigureTransferPrompt(u8 *, int, int, CB),
    SetTransferDialogText(u8 *, int, int), SetMessageArg(u8 *, int, int),
    ExpandTextMarkers(u8 *, int), ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ConfigurePromptActions_02038290(u8 *, u8 *, CB, CB, CB, CB, CB), RegisterTransferChannelItem(int);
}

extern "C" void OpenSceneTextOptions_021fdd7c(u8 *s) {
  CB first, second;
  StartTransferPromptAction(s, target_02205640);
  ConfigureTransferPrompt(s, 1, 1, target_02204fa0[289]);
  SetTransferDialogText(s, GetMessageString(gMessageBank, 0x7000f), 0);
  SetMessageArg(s + 0x28cc8, 0, *(int *)(s + 0x39fb0));
  ExpandTextMarkers(s + 0x28cc8,
                  GetMessageString(gMessageBank, *(int *)(s + 0x28e50)));
  ShowTransferMenuPrompt(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
  second = target_02204fa0[400];
  second.encodedThisAdjustment -= 112;
  first = target_02204fa0[370];
  first.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(s, s + 0x28610, first, second, gNoCallback,
                  gNoCallback, gNoCallback);
  RegisterTransferChannelItem(*(int *)(s + 0x28e7c));
}
