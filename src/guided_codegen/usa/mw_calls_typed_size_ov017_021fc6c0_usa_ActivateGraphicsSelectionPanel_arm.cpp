/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateGraphicsSelectionPanel ov017_021fc6c0_usa_ActivateGraphicsSelectionPanel
#define ResetTextEditorState target_0203b330
#define OpenTextInputEditor target_0203b350
#define ClearObjectNameEntry target_02030f94
#define SetAnimationActive target_0200ee2c
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define SetAnimationCallback target_0200ee5c
#define SetGraphicsToolEnabled target_021fefa4
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" {
void ResetTextEditorState(u8 *), OpenTextInputEditor(u8 *, int);
int ClearObjectNameEntry(int, int);
}
extern "C" void ActivateGraphicsSelectionPanel(u8 *self,
                                                                  u8 *item) {
  ActivateButtonAndPlaySound(self, item, 0, 1, 0);
  ResetTextEditorState(self + 0xfbd8);
  OpenTextInputEditor(self + 0xfbd8,
                  ClearObjectNameEntry(target_021cad24.cursor, target_021a2c64));
  SetAnimationActive(self + 0x1a978, 1);
  RestartControlAnimation(self + 0x38, 8);
  {
    MemberCallbackRecord p = {target_02205524[29].functionAddress,
                              target_02205524[29].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xec) = p;
  }
  self[0x58] |= 128;
  SetAnimationActive(self + 0x88b8, 0);
  SetAnimationCallback(self + 0xc84, 0, target_020bfc00);
  SetGraphicsToolEnabled(self, 1);
}
