/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelPromptWindow main_020387d4_usa_point_update
#define SetControlVisibility target_0200ea20
#define gSceneSteps target_020c1478
/* NAMES END */
#include "wwdiy/menu_ui.h"

extern void SetControlVisibility(void *, int);

/* Closes the prompt window without a button choice: hides promptControl
 * and buttons 2, 3, 5, 0, 1 and 6 (not button 4) and starts
 * MENU_SCENE_STEP_CLOSE_SINGLE_ALT (ClosePromptSingleAlt, a copy of the
 * single-button close, which then calls onClose) on the prompt list. */
void CancelPromptWindow(SceneBase *scene) {
    void *control;

    control = scene->promptControl;
    if (control != 0) {
        SetControlVisibility(control, 0);
    }
    SetControlVisibility(&scene->promptButtons[PROMPT_CHOICE_FIRST], 0);
    SetControlVisibility(&scene->promptButtons[PROMPT_CHOICE_SECOND], 0);
    SetControlVisibility(&scene->promptButtons[PROMPT_SINGLE_A], 0);
    SetControlVisibility(&scene->promptButtons[PROMPT_PAIR_FIRST], 0);
    SetControlVisibility(&scene->promptButtons[PROMPT_PAIR_SECOND], 0);
    SetControlVisibility(&scene->promptButtons[PROMPT_SINGLE_B], 0);
    scene->promptList.timer = 0;
    {
        SceneCallback next;
        next.function = gSceneSteps[MENU_SCENE_STEP_CLOSE_SINGLE_ALT].function;
        next.adjust = gSceneSteps[MENU_SCENE_STEP_CLOSE_SINGLE_ALT].adjust - SCENE_CALLBACK_ADJUST;
        scene->promptList.step = next;
    }
}
