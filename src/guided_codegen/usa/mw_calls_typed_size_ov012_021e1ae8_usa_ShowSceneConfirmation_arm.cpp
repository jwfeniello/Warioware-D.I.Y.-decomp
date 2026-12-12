/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneConfirmation_021e1ae8 ov012_021e1ae8_usa_ShowSceneConfirmation
#define gNoCallback target_020bfc00
#define ActivateScenePrompt target_021e2c54
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ecd00[];
void ActivateScenePrompt(u8 *, u8 *);
}

extern "C" void ShowSceneConfirmation_021e1ae8(u8 *s, u8 *w) {
  ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  if (*(int *)(s + 0x1e81c) == 1)
    ActivateScenePrompt(s, s + 0x112e4);
  int msg = GetMessageString(gMessageBank, 0xa0015);
  SizePromptToText(s, s + 0x27e4, msg, 608, 1, 11, 12, 20);
  MemberCallbackRecord cb = target_021ecd00[120];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(s, 0, cb, gNoCallback, gNoCallback, gNoCallback,
                  gNoCallback);
}
