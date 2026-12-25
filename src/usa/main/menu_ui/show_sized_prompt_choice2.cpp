#include "wwdiy/menu_ui.h"
extern "C" {
extern SceneCallback gNoCallback;
// (scene, tiles, message, textFirstTile, darkenBehindPrompt, openSound, closeSound,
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
