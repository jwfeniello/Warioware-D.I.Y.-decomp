/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSelectedGraphicsTool ov017_021f944c_usa_ResetSelectedGraphicsTool
#define SetAnimationCallback target_0200ee5c
#define GetObjectFrameTileCount target_0203127c
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void ResetSelectedGraphicsTool(u8 *self) {
  target_021a2ba0 = *(int *)(self + 0xfbd0);
  *(int *)(self + 0xfbcc) =
      GetObjectFrameTileCount(target_021cad24.cursor, target_021a2c64);
  self[0xcb0] &= ~1;
  SetAnimationCallback(self + 0x9ec8, 0, target_020bfc00);
  SetAnimationCallback(self + 0xa280, 0, target_020bfc00);
  target_021a2ba4 = -1;
  ShowControlWithParams(self + 0xf7d8, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {target_02205524[79].functionAddress,
                              target_02205524[79].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xf88c) = p;
  }
}
