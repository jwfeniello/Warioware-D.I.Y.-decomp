/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionGraphicsPanel ov017_021fbb44_usa_PositionGraphicsPanel
#define RestartControlAnimation target_0200f274
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void PositionGraphicsPanel(u8 *self) {
  RestartControlAnimation(self + 0xfbd8, 8);
  {
    MemberCallbackRecord p = {target_02205524[42].functionAddress,
                              target_02205524[42].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xfc8c) = p;
  }
  SetAnimationActive(self + 0x1a808, 0);
  SetAnimationCallback(self + 0xc84, 0, target_020bfc00);
}
