#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern Point target_021e2c00[];
}
extern "C" void ov014_021e0200_usa_SetupPanelState(u8 *editor) {
  {
    Point selected = target_021e2c00[40];
    selected.y -= 112;
    *(Point *)(editor + 0x68e8) = selected;
  }
  target_020388fc(editor, editor + 0x2604,
                  target_0200c3cc(target_021a2760, 1703942), 640, 1, 11, 12,
                  20);
  Point pos0, pos1;
  pos1 = target_021e2c00[13];
  pos1.y -= 112;
  pos0 = target_021e2c00[17];
  pos0.y -= 112;
  target_02038290(editor, 0, pos0, pos1, target_020bfc00, target_020bfc00,
                  target_020bfc00);
}
