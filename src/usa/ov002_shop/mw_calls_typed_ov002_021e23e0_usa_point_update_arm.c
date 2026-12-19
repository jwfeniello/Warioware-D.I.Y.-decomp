/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlashStage5Tile ov002_021e23e0_usa_point_update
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

/* Unlock announcement of stage 5 (ShopScene.announcedStage 5; called
 * by RunUnlockAnnouncement): stops `control`'s done callback and makes
 * stage tile 5 flash, alternating animations 0x8B and 0x8d every 15
 * frames from frame 30 to 90; when done the tile runs UnlockStage5
 * (gShopSteps[SHOP_STEP_UNLOCK_STAGE_5]). */
void FlashStage5Tile(ShopScene *scene, ShopControl *control) {
    u8 *motion;

    motion = scene->stageTiles[5].motion;
    control->done = gNoCallback;
    ClearMotion(motion);
    PushAnimationChangeKeyframe(motion, 0, 0x8B);
    PushAnimationChangeKeyframe(motion, 30, 0x8D);
    PushAnimationChangeKeyframe(motion, 45, 0x8B);
    PushAnimationChangeKeyframe(motion, 60, 0x8D);
    PushAnimationChangeKeyframe(motion, 75, 0x8B);
    PushAnimationChangeKeyframe(motion, 90, 0x8D);
    {
        SceneCallback step = gShopSteps[SHOP_STEP_UNLOCK_STAGE_5];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->stageTiles[5].done = step;
    }
}
