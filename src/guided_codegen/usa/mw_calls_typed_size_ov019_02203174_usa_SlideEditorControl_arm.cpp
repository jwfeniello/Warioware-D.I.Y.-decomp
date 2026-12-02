
#include "src/guided_codegen/usa/ov019_editor_panel.h"
struct Display {
  u8 pad[0xb4];
  int scroll;
};
extern "C" {
extern Display target_020c94f4;
void target_0200ef44(u8 *, short, short),
    target_0200f084(u8 *, short, short, int, int);
}
extern "C" void ov019_02203174_usa_SlideEditorControl(u8 *editor, u8 *control,
                                                      int horizontal) {
  short x = -target_020c94f4.scroll;
  short y = -(*(int *)(editor + 0x2b85c)) * 8;
  target_0200ef44(control, x, y);
  target_0200f084(control, (short)(horizontal ? x + 256 : x),
                  (short)(horizontal ? y : y - 192), 8, 2);
  {
    EditorPoint p = {target_0220b5e0[117].x, target_0220b5e0[117].y - 112};
    *(EditorPoint *)(control + 0x5c) = p;
  }
  {
    EditorPoint p = {target_0220b5e0[214].x, target_0220b5e0[214].y - 112};
    *(EditorPoint *)(control + 0xb4) = p;
  }
}
