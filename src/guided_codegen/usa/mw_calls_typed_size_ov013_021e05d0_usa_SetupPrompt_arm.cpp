#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e3440[];
}
extern "C" void ov013_021e05d0_usa_SetupPrompt(u8 *editor, u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_020388fc(editor, editor + 0x2500,
                  target_0200c3cc(target_021a2760, 0xc0006), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0;
  pos0 = target_021e3440[38];
  pos0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, pos0, target_020bfc00, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
