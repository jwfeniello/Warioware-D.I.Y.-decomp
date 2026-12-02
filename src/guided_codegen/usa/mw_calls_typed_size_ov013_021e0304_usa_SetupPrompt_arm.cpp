#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2c24[];
extern MemberCallbackRecord target_021e3440[];
}
extern "C" void ov013_021e0304_usa_SetupPrompt(u8 *editor, u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  if (*(int *)(target_021a2c24) == 1) {
    target_020388fc(editor, editor + 0x2500,
                    target_0200c3cc(target_021a2760, 786436), 512, 1, 11, 12,
                    20);
  } else {
    target_020388fc(editor, editor + 0x2500,
                    target_0200c3cc(target_021a2760, 786433), 512, 1, 11, 12,
                    20);
  }
  MemberCallbackRecord pos0;
  pos0 = target_021e3440[33];
  pos0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, pos0, target_020bfc00, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
