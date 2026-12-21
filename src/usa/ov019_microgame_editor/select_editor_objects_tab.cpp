typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
void ShowTimedButtonHint(MicrogameEditor *, void *, int, int), SetEntryAnimation(EditorControl *, int, int),
    FinishSpriteImageAnimation(void *), RefreshEditorObjectToolbar(MicrogameEditor *, int, int, int),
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
    ShowTimedButtonHint(editor, button, 0, 0);
  editor->tab = 1;
  SetEntryAnimation(&editor->controls2AC8[26], 0, editor->tab == 0);
  SetEntryAnimation(&editor->controls2AC8[27], 0, editor->tab == 1);
  if (!button) {
    FinishSpriteImageAnimation(editor->controls2AC8[26].image);
    FinishSpriteImageAnimation(editor->controls2AC8[27].image);
  }
  RefreshEditorObjectToolbar(editor, 0, 0, 0);
  if (button)
    PlaySoundEffect(editor->soundEffects, 13);
  ResetEditorIdleTimer(editor);
}
