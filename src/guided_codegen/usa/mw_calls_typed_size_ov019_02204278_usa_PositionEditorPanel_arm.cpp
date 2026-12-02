
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" void target_0200f084(u8 *, short, short, int, int);
extern "C" void
ov019_02204278_usa_ConfigureEditorPanel(u8 *editor,
                                        MemberCallbackRecord callback) {
  target_0200f084(editor + 0xec00, 0, 192, 8, 2);
  editor[0xec2c] &= ~1;
  *(MemberCallbackRecord *)(editor + 0xecb4) = callback;
}
