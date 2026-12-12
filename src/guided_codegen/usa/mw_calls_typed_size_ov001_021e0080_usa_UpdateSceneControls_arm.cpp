/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0080 ov001_021e0080_usa_UpdateSceneControls
#define gNoCallback target_020bfc00
#define DisplayMenuDateAndTime target_021e014c
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e0580[];
void DisplayMenuDateAndTime(u8 *);
}
extern "C" void UpdateSceneControls_021e0080(u8 *editor) {
  DisplayMenuDateAndTime(editor);
  MemberCallbackRecord callback0, callback1;
  callback1 = target_021e0580[14];
  callback1.encodedThisAdjustment -= 112;
  callback0 = target_021e0580[12];
  callback0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, callback0, callback1, gNoCallback,
                  gNoCallback, gNoCallback);
}
