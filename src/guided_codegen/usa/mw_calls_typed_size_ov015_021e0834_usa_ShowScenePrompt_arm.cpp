/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowScenePrompt ov015_021e0834_usa_ShowScenePrompt
#define CompareGameRecordData target_020308d8
#define InitPromptAnimAndPosition target_021e0a70
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021b5d24[];
extern u8 target_021c5d24[];
extern MemberCallbackRecord target_021e3040[];
int CompareGameRecordData(u8 *, u8 *);
void InitPromptAnimAndPosition(u8 *);
}
extern "C" void ShowScenePrompt(u8 *editor) {
  int sceneState =
      CompareGameRecordData(target_021b5d24, (u8 *)(*(int *)(target_021c5d24)));
  if (sceneState != 0) {
    InitPromptAnimAndPosition(editor);
  } else {
    int resource = GetMessageString(gMessageBank, 3407875);
    SizePromptToText(editor, editor + 0x12548, resource, 512, 1, 11, 12, 20);
    MemberCallbackRecord callback0, callback1;
    callback1 = target_021e3040[33];
    callback1.encodedThisAdjustment -= 112;
    callback0 = target_021e3040[29];
    callback0.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(editor, 0, callback0, callback1, target_020bfc00,
                    target_020bfc00, target_020bfc00);
  }
}
