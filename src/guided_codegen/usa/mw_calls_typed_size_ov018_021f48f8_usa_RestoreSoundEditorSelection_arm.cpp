#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
void target_021f4620(u8 *, u8 *), target_020956d8(u8 *, u8 *, int),
    target_021f4af8(u8 *, int, int), target_0200ea20(u8 *, int),
    target_02005ba4(u8 *, int);
int target_021f78e4(u8 *), target_021f78a0(u8 *), target_021ed3c8(u8 *, int),
    target_021f7958(u8 *);
extern u8 *target_021a2c1c;
extern int target_021a2bfc;
}
extern "C" void ov018_021f48f8_usa_RestoreSoundEditorSelection(u8 *editor,
                                                               u8 *control) {
  target_021f4620(editor, control);
  bool active = target_021f78e4(editor) != 0;
  int old = target_021f78a0(editor);
  {
    MemberCallbackRecord p = {target_0220a244[12].functionAddress,
                              target_0220a244[12].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xa4) = p;
  }
  target_020956d8(editor + 0x1e9e8, target_021a2c1c, 0x19e7);
  int changed = 0, selectionChanged = 0;
  if (active != target_021f78e4(editor))
    changed = 1;
  if (old != target_021f78a0(editor))
    selectionChanged = 1;
  target_021f4af8(editor, changed, selectionChanged);
  if (target_021ed3c8(target_021a2c1c, target_021a2bfc)) {
    if (target_021f7958(editor))
      target_0200ea20(editor + 0xb91c, 1);
    else
      target_0200ea20(editor + 0xb91c, 0);
  }
  target_02005ba4(editor + 0x25a0, 16);
  editor[0x209e9] = 0;
}
