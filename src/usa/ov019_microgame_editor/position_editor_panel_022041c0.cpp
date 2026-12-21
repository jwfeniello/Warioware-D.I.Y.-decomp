#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" void MoveDisplayObjectTo(EditorPanel *, short x, short y, int, int);

/* Slides previewPanel to (0, 56) stops it taking
 * touches (CONTROL_ENABLED) and makes `onFinish` its onFinish step. */
extern "C" void PositionEditorPanel_022041c0(MicrogameEditor *editor,
                                        MemberCallbackRecord onFinish) {
  MoveDisplayObjectTo(&editor->previewPanel, 0, 56, 8, 4);
  editor->previewPanel.inputFlags &= ~CONTROL_ENABLED;
  *(MemberCallbackRecord *)&editor->previewPanel.onFinish = onFinish;
}
