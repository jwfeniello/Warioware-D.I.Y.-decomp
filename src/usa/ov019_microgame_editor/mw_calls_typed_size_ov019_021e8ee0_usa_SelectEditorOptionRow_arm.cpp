/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorOptionRow ov019_021e8ee0_usa_SelectEditorOptionRow
#define IsWinConditionsLocked target_02206698
#define IsRuleItemLocked target_02206510
#define gMicrogameEditorCallbacks target_0220b5e0
#define MoveDisplayObjectToObject target_0200f144
#define ShowEditorActionChoiceHelp target_021ffb18
#define StopEditorExample target_022061a0
#define StartEditorSwitchPreview target_021f944c
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
/* EditorControl.flags as bit fields: bit 3 is CONTROL_VISIBLE. */
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};
extern "C" {
extern EditorCallback gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
/* IsWinConditionsLocked takes only the editor; the button is passed as in
 * the retail call. */
int IsWinConditionsLocked(MicrogameEditor *, EditorControl *),
    IsRuleItemLocked(MicrogameEditor *, int object, int rule, int item);
void MoveDisplayObjectToObject(EditorControl *, EditorControl *, int, int),
    ShowEditorActionChoiceHelp(MicrogameEditor *, int), StopEditorExample(MicrogameEditor *),
    StartEditorSwitchPreview(MicrogameEditor *), SetControlVisibility(EditorPanel *, int),
    PlaySoundEffect(void *, int), ResetEditorIdleTimer(MicrogameEditor *);
}

/* The row panel at 0x17868: rowButtons[0]-[3] are rows, [4] the cursor. */
#define ROW_BUTTONS 4
#define ROW_CURSOR rowButtons[4]

/* Touch handler of a row button (rowButtons): unless the part is
 * locked (IsWinConditionsLocked in state 67, IsRuleItemLocked
 * otherwise; both return 1 when locked) or the row is already picked,
 * makes its id the picked value (pickedValue) and moves the row cursor to
 * it. Shows the help for the number of shown rows. In state 37 resets the
 * editor controls; in states 24, 56 and 67 loads the object preview, clears
 * panelF7E8's time, hides it and sets its onUpdate to callback 97 (this
 * adjustment reduced by 0x70). Plays sound 14 and resets the idle timer. */
extern "C" void SelectEditorOptionRow(MicrogameEditor *editor, EditorControl *button) {
  if (editor->state.current == EDITOR_WIN_SWITCH_TEST) {
    if (IsWinConditionsLocked(editor, button))
      return;
  } else if (IsRuleItemLocked(editor, editor->object, editor->rule,
                                     editor->item))
    return;
  if (editor->pickedValue == button->id)
    return;
  editor->pickedValue = button->id;
  MoveDisplayObjectToObject(&editor->ROW_CURSOR, button, 8, 4);
  int shown = 0;
  for (int i = 0; i < ROW_BUTTONS; i++)
    if (((Flags *)&editor->rowButtons[i].flags)->shown)
      shown = i + 1;
  ShowEditorActionChoiceHelp(editor, shown);
  switch (editor->state.current) {
  case EDITOR_GO_DIRECTION_KIND:
    StopEditorExample(editor);
    break;
  case EDITOR_SWITCH_TEST:
  case EDITOR_SWITCH_ACTION:
  case EDITOR_WIN_SWITCH_TEST: {
    StartEditorSwitchPreview(editor);
    editor->panelF7E8.time = 0;
    SetControlVisibility(&editor->panelF7E8, 0);
    EditorCallback callback = gMicrogameEditorCallbacks[97];
    callback.words[1] -= 112;
    editor->panelF7E8.onUpdate = callback;
    break;
  }
  }
  PlaySoundEffect(editor->soundEffects, 14);
  ResetEditorIdleTimer(editor);
}
