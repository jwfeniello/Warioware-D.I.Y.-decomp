/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreGraphicsEditorPositions ov017_021fbd7c_usa_RestoreGraphicsEditorPositions
#define EnableButtonAndRefresh target_0200e47c
#define SetScrollValueBottom_021fb984 target_021fb984
#define RestoreFrameEditorPanel_021fd548 target_021fd548
#define SetGraphicsToolEnabled target_021fefa4
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void RestoreGraphicsEditorPositions(u8 *self) {
  self[0x58] &= ~128;
  SetScrollValueBottom_021fb984(self + 0xfbd8, 2);
  EnableButtonAndRefresh(self + 0x1a808);
  EnableButtonAndRefresh(self + 0x1a978);
  {
    MemberCallbackRecord p = {target_02205524[41].functionAddress,
                              target_02205524[41].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0x1b208) = p;
  }
  {
    MemberCallbackRecord p = {target_02205524[40].functionAddress,
                              target_02205524[40].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0x1b210) = p;
  }
  RestoreFrameEditorPanel_021fd548(self);
  SetGraphicsToolEnabled(self, 1);
}
