/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideNumberRows ov002_021e65f4_usa_call
#define HasStageScore ov002_021e97a4_usa_call
#define PushShownMotionKeyframe target_0200d75c
#define gSaveManager target_021a2d24
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/shop.h"
#include "wwdiy/save.h"
#include "wwdiy/widget.h"

extern SaveManager gSaveManager;
void PushShownMotionKeyframe(void *motion, int time, int animation, int x, int y, int curve);
void ClearMotion(void *motion);

/* Slides a panel's number rows (statList or scoreList) over 8 frames: with
 * `show` in from 64 pixels to the left, otherwise from where they are out
 * to the left. */
void SlideNumberRows(ShopScene *scene, MenuSprite *list, int show)
{
    ClearMotion(list->motion);
    if (show) {
        PushShownMotionKeyframe(list->motion, 0, -1, -64, 0, MOTION_CURVE_EASE_OUT);
        PushShownMotionKeyframe(list->motion, 8, -1, 0, 0, MOTION_CURVE_HOLD);
    } else {
        PushShownMotionKeyframe(list->motion, 0, -1, list->motionX, 0, MOTION_CURVE_EASE_IN);
        PushShownMotionKeyframe(list->motion, 8, -1, -64, 0, MOTION_CURVE_HOLD);
    }
}

/* Whether a Game Blender stage has a best score, so that "clear scores" has
 * something to clear. */
int HasStageScore(ShopScene *scene, int stage)
{
    int i;

    for (i = 0; i < BLENDER_STAGE_SCORES; i++) {
        if (gSaveManager.record.stageScores[stage][i] != 0)
            return 1;
    }
    return 0;
}
