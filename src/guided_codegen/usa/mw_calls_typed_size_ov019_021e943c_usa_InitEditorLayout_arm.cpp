#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_02005be0(u8 *, int), target_02005ba4(u8 *, int),
    target_02005bb0(u8 *, int), target_02012198(u8 *, int, int, int, int);
}
extern "C" void ov019_021e943c_usa_InitEditorLayout(u8 *editor) {
  target_02005bb0(editor + 0x29e8, 16);
  target_02005be0(editor + 0x29e0, 0);
  target_02005ba4(editor + 0x29d8, 174);
  target_02012198(editor + 0x2b1d8, 2, 16, 16, 1);
  EditorPoint p = {target_0220b5e0[205].x, target_0220b5e0[205].y - 112};
  *(EditorPoint *)(editor + 0x2b28c) = p;
}
