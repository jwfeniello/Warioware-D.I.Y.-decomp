#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void ov017_021fbd7c_usa_RestoreGraphicsEditorPositions(u8 *self) {
  self[0x58] &= ~128;
  target_021fb984(self + 0xfbd8, 2);
  target_0200e47c(self + 0x1a808);
  target_0200e47c(self + 0x1a978);
  {
    EditorPoint p = {target_02205524[41].x, target_02205524[41].y - 112};
    *(EditorPoint *)(self + 0x1b208) = p;
  }
  {
    EditorPoint p = {target_02205524[40].x, target_02205524[40].y - 112};
    *(EditorPoint *)(self + 0x1b210) = p;
  }
  target_021fd548(self);
  target_021fefa4(self, 1);
}
