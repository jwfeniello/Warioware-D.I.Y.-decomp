
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern Point target_020bfc00;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038290(u8 *, int, Point, Point, Point, Point, Point);
void target_021eca38(u8 *), target_0200ea20(u8 *, int);
}
extern "C" void ov017_021eae30_usa_ConfigureSelectionPrompt(u8 *editor,
                                                            u8 *control) {
  if (target_021f4ea4(editor))
    return;
  target_02037bd4(editor, control, 0, 1, 0);
  target_020388fc(editor, editor + 0x2b00,
                  target_0200c3cc(target_021a2760, 0xe0002), 512, 1, 11, 12,
                  20);
  Point a, b;
  b = target_02202600[44];
  b.y -= 112;
  a = target_02202600[45];
  a.y -= 112;
  target_02038290(editor, 0, a, b, target_020bfc00, target_020bfc00,
                  target_020bfc00);
  target_021eca38(editor);
  for (int i = 0; i < 2; i++)
    target_0200ea20(editor + 0x1cab0 + i * 0x170, 0);
}
