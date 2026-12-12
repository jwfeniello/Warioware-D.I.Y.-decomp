/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RedrawSetupTextAndLowerPreview ov019_02204984_usa_TransitionEditorMode
#define PositionEditorPanel_0220421c target_0220421c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord target_0220b5e0[];  /* the editor's member callbacks */
void target_021f33e4(MicrogameEditor *, int, int rows, int), target_021f1b0c(MicrogameEditor *, int, int rows, int),
    PositionEditorPanel_0220421c(MicrogameEditor *, MemberCallbackRecord onFinish);
}
#define SETUP_CLOSED_CALLBACK 29

/* Redraws the text of the item being set up, the win-condition group
 * (021f33e4) in states 64, 66 and 67, the rule (021f1b0c) otherwise, and
 * slides previewPanel to y 147 with onFinish callback 29 (its this
 * adjustment reduced by 112 = 2 x 0x38, as every table callback). */
extern "C" void RedrawSetupTextAndLowerPreview(MicrogameEditor *editor) {
  int state = editor->state.current;
  /* Kept negated: the plain `state == 64 || ...` compiles differently. */
  if (!(state != EDITOR_WIN_GROUP && state != EDITOR_PICK_WIN_CONDITION && state != 67))
    target_021f33e4(editor, 18, 21, 0);
  else
    target_021f1b0c(editor, 18, 21, 0);
  MemberCallbackRecord p = target_0220b5e0[SETUP_CLOSED_CALLBACK];
  p.encodedThisAdjustment -= 112;
  PositionEditorPanel_0220421c(editor, p);
}
