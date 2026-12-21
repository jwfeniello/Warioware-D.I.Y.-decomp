typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;
extern s32 gShopBooth;
extern s32 gShopKind;
u32 JumpObjectMotionToEnd(void *);
void SetControlVisibility(void *, s32);
void SetMotionReverse(void *, s32);
void RestoreMaskDisplay(void *);
void ShowStagePlate(ShopScene *);
void SetViewDisplay(ShopScene *, u32, s32, s32);
void LoadViewBackgrounds(ShopScene *, u32, s32, s32);
void SelectHomeOption(ShopScene *, s32, s32);
void SelectBoothOption(ShopScene *, s32, s32);
void SelectRankingBoothOption(ShopScene *, s32, s32);
void ShowStageScorePanel(ShopScene *, s32);

/* Step run when `control` is done: clears bit 0 of gScreens word 0x114,
 * restores the display of the text widget and unlocks the scene's
 * control. */
void RestoreDisplayAndClearCallback(ShopScene *scene, ShopControl *control) {
    control->done = gNoCallback;
    SHOP_SCREEN_WORD(0x114) = (s32) (SHOP_SCREEN_WORD(0x114) & ~1);
    RestoreMaskDisplay(&scene->textWidget);
    scene->base.control.flags = (u8) (scene->base.control.flags & ~SCENE_CONTROL_LOCKED);
}

/* Step run when `control` is done: enters the booth view of gShopBooth,
 * selecting its category (booths 0-2, which also sets gShopKind) or its
 * first option (booth 3), and ends the pair buttons' animations. */
void SelectMenuCategoryAndLoad(ShopScene *scene, ShopControl *control) {
    SetViewDisplay(scene, 2U, 0, 1);
    LoadViewBackgrounds(scene, 2U, 0, 1);
    if (gShopBooth != 3) {
        gShopKind = gShopBooth;
        SelectBoothOption(scene, 0, 1);
    } else {
        gShopKind = 0;
        SelectRankingBoothOption(scene, 0, 1);
    }
    JumpObjectMotionToEnd(&scene->pairSprites[0]);
    SetMotionReverse(&scene->pairSprites[1], 0);
    JumpObjectMotionToEnd(&scene->pairSprites[1]);
    SetControlVisibility(&scene->pairSprites[1], 0);
    control->done = gNoCallback;
}

/* Step run when `control` is done: selects the home option of gShopBooth and
 * hides the first action button. The scene comes in as an int, as the
 * matched code was compiled. */
void SelectFourOptionMenuEntryVisual(s32 scene, ShopControl *control) {
    SelectHomeOption((ShopScene *) scene, gShopBooth, 1);
    SetMotionReverse(&((ShopScene *) scene)->actionButtons[0], 0);
    JumpObjectMotionToEnd(&((ShopScene *) scene)->actionButtons[0]);
    SetControlVisibility(&((ShopScene *) scene)->actionButtons[0], 0);
    JumpObjectMotionToEnd(&((ShopScene *) scene)->actionButtons[1]);
    control->callbackAC = gNoCallback;
    control->done = gNoCallback;
}

/* Step run when `control` is done: shows the score digits and the stage
 * plate's badge (SHOP_FLAG_BADGE_SHOWN). */
void ShowEntryBadgeAndScore(ShopScene *scene, ShopControl *control) {
    scene->flags = (u8) (scene->flags | SHOP_FLAG_BADGE_SHOWN);
    ShowStageScorePanel(scene, 1);
    ShowStagePlate(scene);
    control->done = gNoCallback;
}
