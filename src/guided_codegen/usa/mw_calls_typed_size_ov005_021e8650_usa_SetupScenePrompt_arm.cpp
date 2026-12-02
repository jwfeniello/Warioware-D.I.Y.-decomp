#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[];
void target_021fcb2c(u8 *, int, u8 *, u8 *);
}
extern "C" void ov005_021e8650_usa_SetupScenePrompt(u8 *editor) {
  target_021fcb2c(editor, target_0200c3cc(target_021a2760, 458900),
                  editor + 0x28610, editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[480];
  pos0.encodedThisAdjustment -= 112;
  target_02038290(editor, editor + 0x28610, pos0, target_020bfc00,
                  target_020bfc00, target_020bfc00, target_020bfc00);
}
