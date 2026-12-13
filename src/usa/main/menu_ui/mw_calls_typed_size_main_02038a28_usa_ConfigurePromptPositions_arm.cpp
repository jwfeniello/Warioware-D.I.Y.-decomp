/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSizedPromptChoice2 main_02038a28_usa_ConfigurePromptCallbacks
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "wwdiy/menu_ui.h"
extern "C" {
extern SceneCallback gNoCallback;
// (scene, tiles, message, textFirstTile, unknown198, openSound, closeSound,
// extra height in pixels): sizes and centres the prompt window around the
// message's text (SetSelectionPromptLayout).
void SizePromptToText(SceneBase *, void *, int, int, int, int, int, int);
void ShowPromptChoice2(SceneBase *, void *, SceneCallback, SceneCallback,
                                     SceneCallback, SceneCallback, SceneCallback);
}

// Sizes the prompt window to `message` (frame `tiles`, text from BG1
// character `textFirstTile`, the usual sounds, and 20 extra pixels,
// probably room for the buttons), then opens it as a two-button choice
// window without promptControl or onOpen; `confirmFirst` runs when the
// first button is chosen.
extern "C" void ShowSizedPromptChoice2(
    SceneBase *scene, void *tiles, int message, int textFirstTile, SceneCallback onFirst,
    SceneCallback onSecond, SceneCallback confirmFirst) {
  SizePromptToText(scene, tiles, message, textFirstTile, 1, MENU_PROMPT_OPEN_SOUND,
                   MENU_PROMPT_CLOSE_SOUND, 20);
  ShowPromptChoice2(scene, 0, onFirst, onSecond, gNoCallback, confirmFirst,
                                  gNoCallback);
}
