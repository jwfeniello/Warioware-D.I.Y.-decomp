/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlashStage6Tile ov002_021e2548_usa_point_update
#define PushAnimationChangeKeyframe target_0200d730
#define gNoCallback target_020bfc00
#define ClearMotion target_0200d814
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;
extern SceneCallback gShopSteps[];
void PushAnimationChangeKeyframe(void *, s32, s32);
void ClearMotion(void *);

/* Unlock announcement of stage 6 (ShopScene.announcedStage 6; called
 * by RunUnlockAnnouncement): stops `control`'s done callback and makes
 * stage tile 6 flash, alternating animations 0x8B and 0x8f every 15
 * frames from frame 30 to 90; when done the tile runs UnlockStage6
 * (gShopSteps[SHOP_STEP_UNLOCK_STAGE_6]). */
void FlashStage6Tile(ShopScene *scene, ShopControl *control) {
    u8 *motion;

    motion = scene->stageTiles[6].motion;
    control->done = gNoCallback;
    ClearMotion(motion);
    PushAnimationChangeKeyframe(motion, 0, 0x8B);
    PushAnimationChangeKeyframe(motion, 30, 0x8F);
    PushAnimationChangeKeyframe(motion, 45, 0x8B);
    PushAnimationChangeKeyframe(motion, 60, 0x8F);
    PushAnimationChangeKeyframe(motion, 75, 0x8B);
    PushAnimationChangeKeyframe(motion, 90, 0x8F);
    {
        SceneCallback step = gShopSteps[SHOP_STEP_UNLOCK_STAGE_6];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->stageTiles[6].done = step;
    }
}
