/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorObjectsTab ov019_021e8338_usa_SelectSecondEditorTab
#define SetEntryAnimation target_02011960
#define SetAnimationTotalDuration target_0200ac00
#define AnimatePromptTextFromTable target_02037cf8
#define RefreshEditorObjectToolbar target_021fd5b0
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
void AnimatePromptTextFromTable(MicrogameEditor *, void *, int, int), SetEntryAnimation(EditorControl *, int, int),
    SetAnimationTotalDuration(void *), RefreshEditorObjectToolbar(MicrogameEditor *, int, int, int),
    PlaySoundEffect(void *, int), ResetEditorIdleTimer(MicrogameEditor *);
}

/* Switches to tab 1 unless it is already shown: the counterpart of
 * SelectEditorStageTab. Animates the button's prompt text (when called from
 * a button), sets tab, shows toolbar control 27 selected and 26 not
 * (without a button, probably finishing their image animations at once),
 * refreshes the object toolbar, plays sound 13 only when called from a
 * button, and resets the idle timer. */
extern "C" void SelectEditorObjectsTab(MicrogameEditor *editor, void *button) {
  if (editor->tab == 1)
    return;
  if (button)
    AnimatePromptTextFromTable(editor, button, 0, 0);
  editor->tab = 1;
  SetEntryAnimation(&editor->controls2AC8[26], 0, editor->tab == 0);
  SetEntryAnimation(&editor->controls2AC8[27], 0, editor->tab == 1);
  if (!button) {
    SetAnimationTotalDuration(editor->controls2AC8[26].image);
    SetAnimationTotalDuration(editor->controls2AC8[27].image);
  }
  RefreshEditorObjectToolbar(editor, 0, 0, 0);
  if (button)
    PlaySoundEffect(editor->soundEffects, 13);
  ResetEditorIdleTimer(editor);
}
