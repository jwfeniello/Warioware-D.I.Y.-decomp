typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
void RefreshEditorObjectToolbar(MicrogameEditor *, int, int, int),
    ResetEditorIdleTimer(MicrogameEditor *);
}

/* Switches to tab 0 unless it is already shown: animates the button's
 * prompt text (when called from a button), sets tab, shows toolbar
 * control 26 selected and 27 not (without a button, probably finishing
 * their image animations at once), refreshes the object toolbar, plays sound 13
 * and resets the idle timer. */
extern "C" void SelectEditorStageTab(MicrogameEditor *editor, void *button) {
  if (editor->tab == 0)
    return;
  if (button)
    ShowTimedButtonHint(editor, button, 0, 0);
  editor->tab = 0;
  SetEntryAnimation(&editor->controls2AC8[26], 0, editor->tab == 0);
  SetEntryAnimation(&editor->controls2AC8[27], 0, editor->tab == 1);
  if (!button) {
    FinishSpriteImageAnimation(editor->controls2AC8[26].image);
    FinishSpriteImageAnimation(editor->controls2AC8[27].image);
  }
  RefreshEditorObjectToolbar(editor, 0, 0, 0);
  PlaySoundEffect(editor->soundEffects, 13);
  ResetEditorIdleTimer(editor);
}
