/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideEditorControl_022030bc ov019_022030bc_usa_SlideEditorControl
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */

#include "src/guided_codegen/usa/ov019_editor_panel.h"
struct Display {
  u8 pad[0xb4];
  int scroll;
};
extern "C" {
extern Display target_020c94f4;
void SetControlPositionAndRefresh(u8 *, short, short),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
}
extern "C" void SlideEditorControl_022030bc(u8 *editor, u8 *control,
                                                      int horizontal) {
  short x = -target_020c94f4.scroll;
  short y = 0;
  SetControlPositionAndRefresh(control, x, y);
  MoveWidgetToAbsolutePositionAlt(control, (short)(horizontal ? x + 256 : x),
                  (short)(horizontal ? y : y - 192), 8, 2);
  {
    MemberCallbackRecord p = {target_0220b5e0[112].functionAddress,
                              target_0220b5e0[112].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x5c) = p;
  }
  {
    MemberCallbackRecord p = {target_0220b5e0[116].functionAddress,
                              target_0220b5e0[116].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xb4) = p;
  }
}
