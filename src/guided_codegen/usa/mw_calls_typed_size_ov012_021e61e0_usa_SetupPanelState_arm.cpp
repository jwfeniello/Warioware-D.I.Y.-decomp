#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2c24[];
extern MemberCallbackRecord target_021ecd00[];
}
extern "C" void ov012_021e61e0_usa_SetupPanelState(u8 *editor) {
  target_020388fc(
      editor, editor + 0x27e4,
      target_0200c3cc(target_021a2760,
                      (*(int *)(target_021a2c24) == 1 ? 655379 : 655377)),
      608, 1, 11, 12, 20);
  MemberCallbackRecord pos0;
  pos0 = target_021ecd00[30];
  pos0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, pos0, target_020bfc00, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
