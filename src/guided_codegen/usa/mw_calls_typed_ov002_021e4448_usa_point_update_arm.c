/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveShelfAndLeave ov002_021e4448_usa_point_update
#define SaveShelf target_020400f8
#define PlaySoundEffect target_02005ba4
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gShopSteps;
void PlaySoundEffect(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void SaveShelf(void *);

/* Places the item and leaves the shop (step 35; ShowShopRecordResult
 * calls it directly when no item rests on the hand): plays sound 9, locks
 * the scene control, lets the shelf save (SaveShelf),
 * fades out over 16 frames and then runs CommitSceneSelection_021e4f28
 * (SHOP_STEP_COMMIT_SELECTION_SET). The table entry is read by byte
 * offset, as the matched code was compiled. */
void SaveShelfAndLeave(ShopScene *scene) {
    u8 last;

    PlaySoundEffect(scene->base.sounds[0], 9);
    scene->base.control.flag21 = 1;
    scene->base.control.flags |= SCENE_CONTROL_LOCKED;
    SaveShelf(&scene->shelf);
    last = 1;
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, 0x10, 1, last);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_COMMIT_SELECTION_SET * 8);
        point.y = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_COMMIT_SELECTION_SET * 8 + 4) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&scene->fade.done = point;
    }
}
