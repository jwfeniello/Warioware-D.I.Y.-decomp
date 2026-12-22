#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/decls/main_graphics.h"

/* Slides previewPanel to (0, 147) stops it taking
 * touches (CONTROL_ENABLED) and makes `onFinish` its onFinish step. */
extern "C" void PositionEditorPanel_0220421c(MicrogameEditor *editor,
                                        MemberCallbackRecord onFinish) {
  MoveDisplayObjectTo(&editor->previewPanel, 0, 147, 8, 4);
  editor->previewPanel.inputFlags &= ~CONTROL_ENABLED;
  *(MemberCallbackRecord *)&editor->previewPanel.onFinish = onFinish;
}
