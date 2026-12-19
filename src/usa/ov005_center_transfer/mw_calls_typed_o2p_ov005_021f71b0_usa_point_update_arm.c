/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStoreScrollDown ov005_021f71b0_usa_point_update
#define ScrollStoreList target_021f37a0
/* NAMES END */
#include "wwdiy/center.h"
#define REPEAT_FRAMES 8

extern unsigned int ScrollStoreList();
extern unsigned char gCenterWork[];
extern SceneCallback gCenterSteps[];
/* Stores an entry of the step table, for a control's receiver. */
#define SET_CALLBACK(field, entry) \
    { \
        struct Point { int x, y; } point; \
        point.x = gCenterSteps[entry].function; \
        point.y = gCenterSteps[entry].adjust + -SCENE_CALLBACK_ADJUST; \
        *(struct Point *)&(field) = point; \
    }

/* The down arrow of the store's scroll bar: one row down, again and again
 * while it is held. */
void PressStoreScrollDown(CenterScene *scene, MenuSprite *arrow, unsigned int unused2, unsigned int unused3)
{
    ScrollStoreList(scene, arrow, ((CenterWork *)*(int *)gCenterWork)->store.row + 1, unused3);
    SET_CALLBACK(arrow->release, CENTER_STEP_RELEASE_STORE_SCROLL_ARROW_B_2)
    SET_CALLBACK(arrow->leave, CENTER_STEP_RELEASE_STORE_SCROLL_ARROW_B)
    SET_CALLBACK(arrow->step, CENTER_STEP_REPEAT_STORE_SCROLL_DOWN)
    ((CenterWork *)*(int *)gCenterWork)->store.repeatTimer = REPEAT_FRAMES;
    return;
}
