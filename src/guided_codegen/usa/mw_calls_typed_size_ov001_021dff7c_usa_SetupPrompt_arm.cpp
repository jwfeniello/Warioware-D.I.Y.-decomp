#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e0580[];
}
extern "C" void ov001_021dff7c_usa_SetupPrompt(u8 *editor) {
  target_020388fc(editor, editor + 0x2618,
                  target_0200c3cc(target_021a2760, 0x10007), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0;
  pos0 = target_021e0580[20];
  pos0.encodedThisAdjustment -= 112;
  target_02038514(editor, pos0, target_020bfc00);
}
