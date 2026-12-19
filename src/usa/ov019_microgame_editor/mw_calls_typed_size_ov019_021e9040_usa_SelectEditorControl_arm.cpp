/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorDirection ov019_021e9040_usa_SelectEditorControl
#define gMicrogameEditorCallbacks target_0220b5e0
#define IsRuleItemLocked target_02206510
#define MoveDisplayObjectToObject target_0200f144
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "generated/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
int IsRuleItemLocked(MicrogameEditor *, int object, int rule, int item);
void MoveDisplayObjectToObject(EditorControl *, EditorControl *, int, int), PlaySoundEffect(void *, int),
    ResetEditorIdleTimer(MicrogameEditor *), SetControlVisibility(EditorPanel *, int);
}

/* Probably the direction panel (the ids become `angle`): directionButtons[10]
 * is its cursor. */
#define DIRECTION_CURSOR directionButtons[10]

/* Touch handler of a direction button: unless the rule item is locked
 * (IsRuleItemLocked returns 1), makes the button's id the angle,
 * moves the direction cursor to it, clears panelF370's time, hides it and
 * sets its onUpdate to callback 96 (this adjustment reduced by 112). Plays
 * sound 14 and resets the idle timer. */
extern "C" void SelectEditorDirection(MicrogameEditor *editor,
                                    EditorControl *button) {
  if (IsRuleItemLocked(editor, editor->object, editor->rule, editor->item))
    return;
  editor->angle = button->id;
  MoveDisplayObjectToObject(&editor->DIRECTION_CURSOR, button, 8, 4);
  editor->panelF370.time = 0;
  SetControlVisibility(&editor->panelF370, 0);
  MemberCallbackRecord p = {gMicrogameEditorCallbacks[96].functionAddress,
                            gMicrogameEditorCallbacks[96].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)&editor->panelF370.onUpdate = p;
  PlaySoundEffect(editor->soundEffects, 14);
  ResetEditorIdleTimer(editor);
}
