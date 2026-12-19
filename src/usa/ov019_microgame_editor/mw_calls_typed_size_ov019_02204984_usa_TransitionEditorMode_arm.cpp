/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RedrawSetupTextAndLowerPreview ov019_02204984_usa_TransitionEditorMode
#define gMicrogameEditorCallbacks target_0220b5e0
#define DrawWinGroupText target_021f33e4
#define DrawEditedRuleText target_021f1b0c
#define PositionEditorPanel_0220421c target_0220421c
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
void DrawWinGroupText(MicrogameEditor *, int, int rows, int), DrawEditedRuleText(MicrogameEditor *, int, int rows, int),
    PositionEditorPanel_0220421c(MicrogameEditor *, MemberCallbackRecord onFinish);
}
#define SETUP_CLOSED_CALLBACK 29

/* Redraws the text of the item being set up, the win-condition group
 * (021f33e4) in states 64, 66 and 67, the rule (021f1b0c) otherwise, and
 * slides previewPanel to y 147 with onFinish callback 29 (its this
 * adjustment reduced by 112 = 2 x 0x38, as every table callback). */
extern "C" void RedrawSetupTextAndLowerPreview(MicrogameEditor *editor) {
  int state = editor->state.current;
  /* Kept negated: the plain `state == EDITOR_WIN_GROUP || ...` compiles differently. */
  if (!(state != EDITOR_WIN_GROUP && state != EDITOR_PICK_WIN_CONDITION && state != EDITOR_WIN_SWITCH_TEST))
    DrawWinGroupText(editor, 18, 21, 0);
  else
    DrawEditedRuleText(editor, 18, 21, 0);
  MemberCallbackRecord p = gMicrogameEditorCallbacks[SETUP_CLOSED_CALLBACK];
  p.encodedThisAdjustment -= 112;
  PositionEditorPanel_0220421c(editor, p);
}
