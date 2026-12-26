#include "wwdiy/menu_ui.h"
extern "C" void ShowPromptPair(SceneBase *, void *, SceneCallback,
                                               SceneCallback, SceneCallback,
                                               SceneCallback);

// Opens the pair window like ShowPromptPair, but the second
// button shows animation 1 instead of 0.
extern "C" void ShowPromptPairSecondLit(
    SceneBase *scene, void *control, SceneCallback onFirst, SceneCallback onSecond,
    SceneCallback onOpen, SceneCallback confirm) {
  ShowPromptPair(scene, control, onFirst, onSecond, onOpen, confirm);
  scene->promptButtons[PROMPT_PAIR_SECOND].id = 1;
}
