#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_02037bd4(u8 *, int, int, int, int),
    target_02012198(u8 *, int, int, int, int), target_02005bb0(u8 *, int);
}
extern "C" void ov019_021e8024_usa_SetupEditorControl(u8 *editor, int mode) {
  target_02037bd4(editor, mode, 0, 1, 0);
  target_02012198(editor + 0x2b1d8, 2, 16, 1, 1);
  EditorPoint p = {target_0220b5e0[106].x, target_0220b5e0[106].y - 112};
  *(EditorPoint *)(editor + 0x2b28c) = p;
  target_02005bb0(editor + 0x29e8, 16);
}
