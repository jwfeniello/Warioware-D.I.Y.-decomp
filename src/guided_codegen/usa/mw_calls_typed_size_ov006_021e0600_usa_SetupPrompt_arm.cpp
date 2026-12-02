#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
}
extern "C" void ov006_021e0600_usa_SetupPrompt(u8 *editor) {
  target_020388fc(editor, editor + 0x2514,
                  target_0200c3cc(target_021a2760, 0x18000c), 768, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0;
  pos0 = target_021e17a0[27];
  pos0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, pos0, target_020bfc00, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
