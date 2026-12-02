#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern Point target_021e3040[];
}
extern "C" void ov015_021e0ac8_usa_SetupPrompt(u8 *editor) {
  target_020388fc(editor, editor + 0x12548,
                  target_0200c3cc(target_021a2760, 0x340002), 512, 1, 11, 12,
                  20);
  Point pos0, pos1;
  pos1 = target_021e3040[28];
  pos1.y -= 112;
  pos0 = target_021e3040[8];
  pos0.y -= 112;
  target_02038290(editor, 0, pos0, pos1, target_020bfc00, target_020bfc00,
                  target_020bfc00);
}
