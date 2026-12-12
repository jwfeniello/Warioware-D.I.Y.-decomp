/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionEditorPanel_02204278 ov019_02204278_usa_ConfigureEditorPanel
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" void MoveWidgetToAbsolutePositionAlt(EditorPanel *, short x, short y, int, int);

/* Slides previewPanel to (0, 192), off the bottom edge, stops it taking
 * touches (CONTROL_ENABLED) and makes `onFinish` its onFinish step. */
extern "C" void PositionEditorPanel_02204278(MicrogameEditor *editor,
                                        MemberCallbackRecord onFinish) {
  MoveWidgetToAbsolutePositionAlt(&editor->previewPanel, 0, 192, 8, 2);
  editor->previewPanel.inputFlags &= ~CONTROL_ENABLED;
  *(MemberCallbackRecord *)&editor->previewPanel.onFinish = onFinish;
}
