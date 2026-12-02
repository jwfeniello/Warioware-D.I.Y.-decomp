#include "src/guided_codegen/usa/ov019_editor_panel.h"
struct Display {
  u8 pad[0x188];
  int mode;
};
extern "C" {
extern Display target_020c94f4;
void target_021f697c(u8 *, int, int, int, int);
void target_021f69e8(u8 *, int, int, int, int);
void target_021f7c94(u8 *);
void target_021f7bf8(u8 *);
void target_0200ef04(u8 *);
void target_0200d75c(u8 *, int, int, int, int, int);
}
extern "C" void ov019_02204a00_usa_ResetEditorPanel(u8 *editor) {
  target_020c94f4.mode = 5;
  *(MemberCallbackRecord *)(editor + 0xf3cc) = target_020bfc00;
  *(MemberCallbackRecord *)(editor + 0xf844) = target_020bfc00;
  *(MemberCallbackRecord *)(editor + 0x11044) = target_020bfc00;
  target_02034430(editor + 0x5ed08, 0);
  target_0200ea20(editor + 0xf370, 0);
  target_0200ea20(editor + 0xf7e8, 0);
  target_0200ea20(editor + 0xfe28, 0);
  target_0200ea20(editor + 0x10fe8, 0);
  target_0200ea20(editor + 0x117f0, 1);
  target_021f697c(editor, 23, 1, *(int *)(editor + 0x2b858) + 18, 21);
  target_021f69e8(editor, 39, 1, *(int *)(editor + 0x2b858), 18);
  target_021f7c94(editor);
  target_021f7bf8(editor);
  target_0200ef04(editor + 0xec00);
  target_0200d75c(editor + 0xec24, 0, -1, -12, 147, 4);
  target_0200d75c(editor + 0xec24, 8, -1, -12, 0, 0);
  target_0200d75c(editor + 0xec24, 20, -1, -12, 0, 0);
  {
    MemberCallbackRecord p = {target_0220b5e0[8].functionAddress,
                              target_0220b5e0[8].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xecb4) = p;
  }
  {
    MemberCallbackRecord p = {target_0220b5e0[157].functionAddress,
                              target_0220b5e0[157].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xec5c) = p;
  }
  editor[0x2b854] = !editor[0x2b854];
}
