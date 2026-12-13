/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnMessageBar main_02039864_usa_linear_guards
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define SaveWidgetPositionAndReset target_0200ee98
#define gSceneSteps target_020c1478
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned short u16;
typedef short s16;

extern void PushShownMotionKeyframe(void *, int, int, int, int, int);
extern void ClearMotion(void *);
extern void SaveWidgetPositionAndReset(void *);

/* Moves the message bar's widget from its y back to MENU_BAR_REST_Y over
 * (32 - y) / 2 frames, and runs UpdateMessageBar when it arrives
 * (MENU_SCENE_STEP_UPDATE_BAR_ALT as its `done` callback). */
void ReturnMessageBar(SceneBase *scene) {
    s16 y;
    u16 frames;
    SceneCallback done;
    SaveWidgetPositionAndReset(&scene->widgets[MENU_BAR_WIDGET]);
    y = MENU_BAR_WIDGET_OF(scene)->y;
    frames = (MENU_BAR_REST_Y - y) / 2;
    if (frames < 1) {
        frames = 1;
    }
    MENU_BAR_WIDGET_OF(scene)->x = 2;
    MENU_BAR_WIDGET_OF(scene)->y = 0;
    MENU_BAR_WIDGET_OF(scene)->motionY = y;
    ClearMotion(scene->widgets[MENU_BAR_WIDGET].motion);
    PushShownMotionKeyframe(scene->widgets[MENU_BAR_WIDGET].motion, 0, -1, 0, y, 1);
    PushShownMotionKeyframe(scene->widgets[MENU_BAR_WIDGET].motion, frames, -1, 0,
                             MENU_BAR_REST_Y, 0);
    done = gSceneSteps[MENU_SCENE_STEP_UPDATE_BAR_ALT];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->widgets[MENU_BAR_WIDGET].done = done;
}
