/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPromptChoice3 main_02038340_usa_ConfigurePromptActions
#define ShowPromptChoice target_020383e8
#define gSceneSteps target_020c1478
/* NAMES END */
#include "wwdiy/menu_ui.h"
extern "C" void ShowPromptChoice(SceneBase *, SceneCallback, void *,
                                               SceneCallback, SceneCallback, SceneCallback,
                                               SceneCallback, SceneCallback, SceneCallback);

// Opens the three-button choice window (buttons 2, 3 and 4,
// SCENE_STEP_OPEN_CHOICE_3) through ShowPromptChoice.
extern "C" void ShowPromptChoice3(
    SceneBase *scene, void *control, SceneCallback onFirst,
    SceneCallback onSecond, SceneCallback onThird,
    SceneCallback onOpen, SceneCallback confirmFirst,
    SceneCallback confirmOther) {
  SceneCallback opening = gSceneSteps[SCENE_STEP_OPEN_CHOICE_3];
  opening.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice(scene, opening, control, onFirst, onSecond, onThird, onOpen,
                                 confirmFirst, confirmOther);
}
