#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ecd00[];
}
extern "C" void ov012_021e6554_usa_SetupPrompt(u8 *editor) {
  target_020388fc(editor, editor + 0x27e4,
                  target_0200c3cc(target_021a2760, 0xa0012), 608, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0, pos1;
  pos1 = target_021ecd00[63];
  pos1.encodedThisAdjustment -= 112;
  pos0 = target_021ecd00[26];
  pos0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, pos0, pos1, target_020bfc00, target_020bfc00,
                  target_020bfc00);
}
