
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" void target_0200f084(u8 *, short, short, int, int);
extern "C" void ov019_02204164_usa_PositionEditorPanel(u8 *editor,
                                                       EditorPoint position) {
  target_0200f084(editor + 0xec00, 0, 0, 8, 4);
  editor[0xec2c] &= ~1;
  *(EditorPoint *)(editor + 0xecb4) = position;
}
