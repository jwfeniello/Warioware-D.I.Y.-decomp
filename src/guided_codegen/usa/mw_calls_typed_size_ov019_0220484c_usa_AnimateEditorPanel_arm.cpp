#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_021f697c(u8 *, int, int, int, int);
void target_021f7c94(u8 *);
void target_0200ef04(u8 *);
void target_0200d75c(u8 *, int, int, int, int, int);
}
extern "C" void ov019_0220484c_usa_AnimateEditorPanel(u8 *editor) {
  target_021f697c(editor, 23, 1, *(int *)(editor + 0x2b858) + 11, 21);
  target_021f7c94(editor);
  editor[0xec2c] &= ~1;
  target_0200ef04(editor + 0xec00);
  short y = *(short *)(editor + 0xec3a);
  target_0200d75c(editor + 0xec24, 0, -1, *(short *)(editor + 0xec38), y, 4);
  target_0200d75c(editor + 0xec24, 8, -1, -12, y, 4);
  target_0200d75c(editor + 0xec24, 16, -1, -12, 56, 0);
  target_0200d75c(editor + 0xec24, 28, -1, -12, 56, 0);
  {
    MemberCallbackRecord p = {target_0220b5e0[30].functionAddress,
                              target_0220b5e0[30].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xecb4) = p;
  }
  editor[0x2b854] = !editor[0x2b854];
}
