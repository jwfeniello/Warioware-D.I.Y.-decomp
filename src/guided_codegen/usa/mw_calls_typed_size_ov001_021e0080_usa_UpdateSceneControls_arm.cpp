#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e0580[];
void target_021e014c(u8 *);
}
extern "C" void ov001_021e0080_usa_UpdateSceneControls(u8 *editor) {
  target_021e014c(editor);
  MemberCallbackRecord callback0, callback1;
  callback1 = target_021e0580[14];
  callback1.encodedThisAdjustment -= 112;
  callback0 = target_021e0580[12];
  callback0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, callback0, callback1, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
