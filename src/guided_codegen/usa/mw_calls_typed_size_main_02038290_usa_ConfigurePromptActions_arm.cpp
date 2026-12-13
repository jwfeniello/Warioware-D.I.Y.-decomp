/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPromptChoice2 main_02038290_usa_ConfigurePromptActions
#define ShowPromptChoice target_020383e8
#define gNoCallback target_020bfc00
#define gSceneSteps target_020c1478
/* NAMES END */
#include "wwdiy/menu_ui.h"
extern "C" {
extern SceneCallback gNoCallback;
void ShowPromptChoice(SceneBase *, SceneCallback, void *, SceneCallback,
                                    SceneCallback, SceneCallback, SceneCallback,
                                    SceneCallback, SceneCallback);
}

// Opens the two-button choice window (buttons 2 and 3,
// SCENE_STEP_OPEN_CHOICE_2) through ShowPromptChoice, with no
// third button.
extern "C" void ShowPromptChoice2(
    SceneBase *scene, void *control, SceneCallback onFirst,
    SceneCallback onSecond, SceneCallback onOpen,
    SceneCallback confirmFirst, SceneCallback confirmOther) {
  SceneCallback opening = gSceneSteps[SCENE_STEP_OPEN_CHOICE_2];
  opening.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice(scene, opening, control, onFirst, onSecond, gNoCallback,
                                 onOpen, confirmFirst, confirmOther);
}
