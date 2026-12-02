#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e2c00[];
}
extern "C" void ov014_021dfdd8_usa_SetupPanelState(u8 *editor, u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  {
    MemberCallbackRecord selected = target_021e2c00[47];
    selected.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x68e8) = selected;
  }
  target_020388fc(editor, editor + 0x2604,
                  target_0200c3cc(target_021a2760, 1703942), 640, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0;
  pos0 = target_021e2c00[46];
  pos0.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, pos0, target_020bfc00, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
