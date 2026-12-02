#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02205fa0[];
void target_021fcb2c(u8 *, int, u8 *, u8 *);
void target_021ff934(u8 *);
}
extern "C" void ov005_021fe434_usa_UpdateSceneControls(u8 *editor) {
  target_021ff934(editor);
  int result24 = target_0200c3cc(target_021a2760, 458821);
  target_021fcb2c(editor, result24, editor + 0x28610, editor + 0x28b60);
  MemberCallbackRecord callback0;
  callback0 = target_02205fa0[132];
  callback0.encodedThisAdjustment -= 112;
  target_02038514(editor, callback0, target_020bfc00);
}
