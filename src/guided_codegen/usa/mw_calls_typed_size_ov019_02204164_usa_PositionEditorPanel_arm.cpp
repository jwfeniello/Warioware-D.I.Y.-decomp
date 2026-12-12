/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionEditorPanel_02204164 ov019_02204164_usa_ConfigureEditorPanel
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */

#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" void MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
extern "C" void
PositionEditorPanel_02204164(u8 *editor,
                                        MemberCallbackRecord callback) {
  MoveWidgetToAbsolutePositionAlt(editor + 0xec00, 0, 0, 8, 4);
  editor[0xec2c] &= ~1;
  *(MemberCallbackRecord *)(editor + 0xecb4) = callback;
}
