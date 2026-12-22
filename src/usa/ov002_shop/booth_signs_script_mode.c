#include "wwdiy/shop.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

#define SHOP_MUSIC_FADE 16         /* frames */

extern unsigned char gSound[], gTutorialScript[];
extern SceneCallback gNoCallback;

void DestructCaseBase(ShopCase *item);
void SetUpViewControls(ShopScene *scene, int view);
void RankShopSales(ShopScene *scene, void *filter, void *save);

/* Shows the two signs of the current booth: slideSprites[0] and
 * categorySprites[15], which slides in from the top, or out when `shown` is
 * 0. With `finish` both jump to the end of their motion. */
void ShowBoothSigns(ShopScene *scene, int shown, int finish)
{
    SetControlVisibility(&scene->slideSprites[0], 1);
    SetEntryAnimation(&scene->slideSprites[0], 0, gShopBooth);
    SetControlVisibility(&scene->categorySprites[15], 1);
    SetMotionReverse(&scene->categorySprites[15], shown);
    SetEntryAnimation(&scene->categorySprites[15], 0, gShopBooth);
    if (finish) {
        JumpObjectMotionToEnd(&scene->slideSprites[0]);
        JumpObjectMotionToEnd(&scene->categorySprites[15]);
    }
}

/* Says `message` in the message window, unless a tutorial script runs (it
 * uses the window itself). */
void ShowShopMessageText(ShopScene *scene, int message)
{
    if (IsTutorialScriptDone(gTutorialScript))
        SetMessageWindowText(scene->base.messageWindow, GetMessageString(gMessageBank, message));
}

/* The index of a Shuffle stage whose theme can be changed (stages 9-13), or
 * -1 for any other stage. */
int GetThemeStageIndex(ShopScene *scene, int stage)
{
    int index = stage - SHOP_STAGE_ROWS_FIRST;

    if (index < 0 || index >= SHOP_THEME_STAGES)
        return -1;
    return index;
}

/* Fades out the preview of a record or game: stops its four tracks
 * (sequence players 11-14) and player 15 over `frames` frames. */
void StopPreviewMusic(ShopScene *scene, int frames)
{
    int i;

    for (i = 0; i < 4; i++)
        NNS_SndPlayerStopSeqByPlayerNo(i + 11, frames);
    NNS_SndPlayerStopSeqByPlayerNo(15, frames);
}

/* Step 19, the end of the fade after the name keyboard: the fade covers
 * both screens again and its callback is cleared. */
void EndKeyboardFade(ShopScene *scene)
{
    scene->fade.engines = GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE;
    scene->fade.done = gNoCallback;
}

/* Step 60, when the tutorial script ends: fades the music out and goes to
 * the scene mode kept in the control's id. */
void RequestModeAfterScript(ShopScene *scene, MenuSprite *control)
{
    StopMusic(gSound, SHOP_MUSIC_FADE);
    RequestSceneMode(scene->base.manager, control->id);
}

/* Step 8: the same, but the new scene replaces the shop instead of coming
 * back to it. */
void ReplaceModeAfterScript(ShopScene *scene, MenuSprite *control)
{
    StopMusic(gSound, SHOP_MUSIC_FADE);
    ReplaceSceneMode(scene->base.manager, control->id);
}

/* Draws the controls of the current view again and ranks the sales again;
 * a command of the tutorial scripts calls it, probably after it changed the
 * save. */
void RefreshShopAfterScript(ShopScene *scene)
{
    SetUpViewControls(scene, gShopView);
    RankShopSales(scene, 0, 0);
}

/* The stage plate's deleting destructor. */
ShopStagePlate *DeletingDestructStagePlate(ShopStagePlate *plate)
{
    DestructPalette(&plate->palette);
    DestructImageBuffer(&plate->stageImages);
    DestructCaseBase(&plate->base);
    OperatorDelete_02002878(plate);
    return plate;
}
