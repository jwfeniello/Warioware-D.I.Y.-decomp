/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreGraphicsSelection ov017_021fb584_usa_RestoreGraphicsSelection
#define SetAnimationCallback target_0200ee5c
#define RefreshObjectAnimationControls target_021fe5a8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" {
void RefreshObjectAnimationControls(u8 *);
}
extern "C" void RestoreGraphicsSelection(u8 *self,
                                                            u8 *item) {
  ActivateButtonAndPlaySound(self, item, 0, 1, 0);
  SetAnimationCallback(self + 0xc84, 0, target_020bfc00);
  MoveWidgetToAbsolutePositionAlt(self + 0x35b0, 0, 0, 8, 4);
  SetAnimationCallback(self + 0x9ec8, 0, target_020bfc00);
  SetAnimationCallback(self + 0xa280, 0, target_020bfc00);
  MoveWidgetToAbsolutePositionAlt(self + 0xa918, 0, 0, 8, 4);
  *(int *)(self + 0xfbd0) = target_021a2ba0 = *(int *)(self + 0xfbc4);
  *(int *)(self + 0xfbc4) = -1;
  RefreshObjectAnimationControls(self);
  SetAnimationActive(self + 0x32d0, 1);
  self[0x58] |= 128;
  RestartControlAnimation(self + 0x38, 8);
  {
    MemberCallbackRecord p = {target_02205524[99].functionAddress,
                              target_02205524[99].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xec) = p;
  }
}
