/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionEditorPanel_0220421c ov019_0220421c_usa_ConfigureEditorPanel
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" void MoveWidgetToAbsolutePositionAlt(EditorPanel *, short x, short y, int, int);

/* Slides previewPanel to (0, 147) stops it taking
 * touches (CONTROL_ENABLED) and makes `onFinish` its onFinish step. */
extern "C" void PositionEditorPanel_0220421c(MicrogameEditor *editor,
                                        MemberCallbackRecord onFinish) {
  MoveWidgetToAbsolutePositionAlt(&editor->previewPanel, 0, 147, 8, 4);
  editor->previewPanel.inputFlags &= ~CONTROL_ENABLED;
  *(MemberCallbackRecord *)&editor->previewPanel.onFinish = onFinish;
}
