/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureGraphicsPrompt ov017_021f97ac_usa_ConfigureGraphicsPrompt
#define PlaySoundEffect target_02005ba4
#define ObjectRulesReferenceValue target_02030b3c
#define ShowSelectionPromptMessage target_02038ab8
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2ba4[];
extern u8 target_021cad24[];
extern MemberCallbackRecord target_02205524[];
void PlaySoundEffect(u8 *, int);
int ObjectRulesReferenceValue(int, int, int);
void ShowSelectionPromptMessage(u8 *, int, u8 *, int);
}
extern "C" void ConfigureGraphicsPrompt(u8 *editor,
                                                           u8 *control) {
  int selectionState =
      ObjectRulesReferenceValue(*(int *)(target_021cad24 + 0xb2c),
                      *(int *)(target_021a2ba4), *(int *)(editor + 0xfbd0));
  if (selectionState != 0) {
    PlaySoundEffect(editor + 0x2668, 3);
    int promptText = GetMessageString(gMessageBank, 1048581);
    SizePromptToText(editor, editor + 0x2618, promptText, 512, 1, 11, 12, 20);
    ConfigurePromptWindow_02038514(editor, target_020bfc00, target_020bfc00);
  } else {
    ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
    ShowSelectionPromptMessage(editor, 1048580, editor + 0x2618, 512);
    MemberCallbackRecord callback0, callback1, callback2;
    callback2 = target_02205524[72];
    callback2.encodedThisAdjustment -= 112;
    callback1 = target_02205524[73];
    callback1.encodedThisAdjustment -= 112;
    callback0 = target_02205524[74];
    callback0.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(editor, 0, callback0, target_020bfc00, callback1, callback2,
                    target_020bfc00);
  }
}
