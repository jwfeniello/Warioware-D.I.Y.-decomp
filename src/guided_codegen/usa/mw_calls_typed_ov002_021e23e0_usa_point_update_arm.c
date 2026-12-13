/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlashStage5Tile ov002_021e23e0_usa_point_update
#define StartAnimationSimple target_0200d730
#define gNoCallback target_020bfc00
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gNoCallback;
extern M2C_UNK gShopSteps;
void StartAnimationSimple(void *, s32, s32);
void UpdateAnimationTimer(void *);

/* Unlock announcement of stage 5 (ShopScene.announcedStage 5; called
 * by ApplySelectedWidgetMode): stops `control`'s done callback and makes
 * stage tile 5 flash, alternating animations 0x8B and 0x8d every 15
 * frames from frame 30 to 90; when done the tile runs RestartMenuControlAnimationA87
 * (gShopSteps[SHOP_STEP_UNLOCK_STAGE_5]). */
void FlashStage5Tile(ShopScene *scene, ShopControl *control) {
    u8 *motion;

    motion = scene->stageTiles[5].motion;
    {
        struct CopyPair7 { s32 first, second; };
        *(struct CopyPair7 *)&control->done = *(const struct CopyPair7 *)&(M2C_FIELD(&gNoCallback, u32 *, 0));
    }
    UpdateAnimationTimer(motion);
    StartAnimationSimple(motion, 0, 0x8B);
    StartAnimationSimple(motion, 0x1E, 0x8D);
    StartAnimationSimple(motion, 0x2D, 0x8B);
    StartAnimationSimple(motion, 0x3C, 0x8D);
    StartAnimationSimple(motion, 0x4B, 0x8B);
    StartAnimationSimple(motion, 0x5A, 0x8D);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&gShopSteps, u32 *, SHOP_STEP_UNLOCK_STAGE_5 * 8);
        point.y = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_UNLOCK_STAGE_5 * 8 + 4) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&scene->stageTiles[5].done = point;
    }
}
