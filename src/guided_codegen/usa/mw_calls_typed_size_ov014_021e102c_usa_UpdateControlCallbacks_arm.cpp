#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
void target_02005ba4(u8 *, int);
void target_02005f30(u8 *, int);
int target_0200604c(u8 *, int);
int target_02039dbc();
}
extern "C" void ov014_021e102c_usa_UpdateControlCallbacks(u8 *editor,
                                                          u8 *control) {
  *(MemberCallbackRecord *)(control + 0xb4) = target_020bfc00;
  int result40 = target_0200c3cc(target_021a2760, 1703937);
  target_020388fc(editor, editor + 0x2604, result40, 640, 1, 11, 12, 20);
  target_02038514(editor, target_020bfc00, target_020bfc00);
  int result160 = target_0200604c(target_020ca010, 24);
  int result164 = target_02039dbc();
  if (result164 != 0) {
    target_02005f30(target_020ca010, 355);
  }
  target_02005ba4(editor + 0x120, 35);
}
