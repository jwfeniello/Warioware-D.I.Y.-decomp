/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorOption ov019_021e8d80_usa_SelectEditorPreviewNote
#define IsRuleItemLocked target_02206510
#define PlaySoundEffect target_02005ba4
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define MoveDisplayObjectToObject target_0200f144
#define DrawEditorOptionCaption target_021fe924
#define StopEditorExample target_022061a0
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
/* EditorControl.flags as bit fields: bit 3 is CONTROL_VISIBLE. */
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};
extern "C" {
int IsRuleItemLocked(MicrogameEditor *, int object, int rule, int item),
    ReadRuleBits(void *bits, int first, int count), ClampUnsigned_021e389c(int, int, int);
void MoveDisplayObjectToObject(EditorControl *, EditorControl *, int, int),
    DrawEditorOptionCaption(MicrogameEditor *, int), StopEditorExample(MicrogameEditor *),
    PlaySoundEffect(void *, int), ResetEditorIdleTimer(MicrogameEditor *);
}

/* The option panel at 0x167C0: optionButtons[0]-[9] are option buttons,
 * [10] is the cursor. */
#define OPTION_BUTTONS 10
#define OPTION_CURSOR optionButtons[10]

/* Touch handler of an option button (optionButtons): unless the rule item
 * is locked (IsRuleItemLocked returns 1), makes its id the picked
 * option (pickedOption; picking it again is ignored except in states 31 and
 * 61) and moves the option cursor to it. Counts the shown option buttons
 * and, unless all 10 are shown, draws the option caption with that count.
 * In states 31 and 49 resets the editor controls; in state 61 the preview
 * display plays sound option + 8 x (bits 4-11 of the action being edited,
 * clamped to 0-7) instead of the button sound. Resets the idle timer. */
extern "C" void SelectEditorOption(MicrogameEditor *editor, EditorControl *button) {
  if (IsRuleItemLocked(editor, editor->object, editor->rule, editor->item))
    return;
  if (editor->state.current != EDITOR_TRAVEL_TYPE && editor->state.current != EDITOR_SOUND &&
      editor->pickedOption == button->id)
    return;
  editor->pickedOption = button->id;
  MoveDisplayObjectToObject(&editor->OPTION_CURSOR, button, 8, 4);
  int shown = 0;
  for (int i = 0; i < OPTION_BUTTONS; i++)
    if (((Flags *)&editor->optionButtons[i].flags)->shown)
      shown = i + 1;
  if (shown != OPTION_BUTTONS)
    DrawEditorOptionCaption(editor, shown);
  switch (editor->state.current) {
  case EDITOR_TRAVEL_TYPE:
  case EDITOR_ROAM_STYLE:
    StopEditorExample(editor);
    PlaySoundEffect(editor->soundEffects, 14);
    break;
  case EDITOR_SOUND: {
    int group = ClampUnsigned_021e389c(
        ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 4, 8), 0, 7);
    ((Display *)&editor->stageDisplay)->playSound(editor->pickedOption + 8 * group, 96);
    break;
  }
  default:
    PlaySoundEffect(editor->soundEffects, 14);
    break;
  }
  ResetEditorIdleTimer(editor);
}
