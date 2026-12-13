/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressPromptChoiceFirst main_02036050_usa_point_update
/* NAMES END */
#include "wwdiy/scene.h"

/* Probably the press handler of the choice window's first button: locks
 * the three choice buttons (SCENE_CONTROL_LOCKED) and makes
 * SCENE_STEP_CONFIRM_FIRST the prompt list's next step, which confirms the
 * choice. */
void PressPromptChoiceFirst(SceneBase *scene) {
    SceneCallback next;

    scene->promptButtons[PROMPT_CHOICE_FIRST].flags |= SCENE_CONTROL_LOCKED;
    scene->promptButtons[PROMPT_CHOICE_SECOND].flags |= SCENE_CONTROL_LOCKED;
    scene->promptButtons[PROMPT_CHOICE_THIRD].flags |= SCENE_CONTROL_LOCKED;
    scene->promptList.timer = 0;
    next.function = gSceneSteps[SCENE_STEP_CONFIRM_FIRST].function;
    next.adjust = gSceneSteps[SCENE_STEP_CONFIRM_FIRST].adjust - SCENE_CALLBACK_ADJUST;
    scene->promptList.step = next;
}
