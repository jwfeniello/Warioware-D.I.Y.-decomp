/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowBoothSigns ov002_021eb1ec_usa_call
#define ShowShopMessageText ov002_021eb284_usa_call
#define GetThemeStageIndex ov002_021ec6dc_usa_body
#define StopPreviewMusic ov002_021ecc44_usa_call
#define EndKeyboardFade ov002_021ed010_usa_body
#define RequestModeAfterScript ov002_021ed038_usa_call
#define ReplaceModeAfterScript ov002_021ed064_usa_call
#define RefreshShopAfterScript ov002_021ed180_usa_call
#define DeletingDestructStagePlate ov002_021ed1ac_usa_call
#define gShopBooth target_021a2bdc
#define gSound target_020ca010
#define StopMusic target_02005f8c
#define JumpObjectMotionToEnd target_0200e360
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define gShopView target_020c0b64
#define gMessageBank target_021a2760
#define gTutorialScript target_021cc990
#define gNoCallback target_020bfc00
#define DestructImageBuffer target_01ff81fc
#define ReplaceSceneMode target_02002288
#define RequestSceneMode target_02002298
#define OperatorDelete_02002878 target_02002878
#define DestructPalette target_0200794c
#define GetMessageString target_0200c3cc
#define SetMotionReverse target_0200ee2c
#define IsTutorialScriptDone target_02034e88
#define DestructCaseBase target_02040a24
#define SetMessageWindowText target_02043ae4
#define SetUpViewControls target_021e7088
#define RankShopSales target_021eb5e4
/* NAMES END */
#include "wwdiy/shop.h"

#define SHOP_MUSIC_FADE 16         /* frames */

extern int gShopBooth, gShopView;
extern unsigned char gSound[], gMessageBank[], gTutorialScript[];
extern SceneCallback gNoCallback;

void DestructImageBuffer(CanvasSurface *image);
void ReplaceSceneMode(void *manager, int mode);
void RequestSceneMode(void *manager, int mode);
void OperatorDelete_02002878(void *object);
void StopMusic(void *sound, int frames);
void DestructPalette(PaletteBuffer *palette);
const char *GetMessageString(void *bank, int message);
void JumpObjectMotionToEnd(void *control);
void SetControlVisibility(void *control, int visible);
void SetMotionReverse(void *control, int reverse);
void SetEntryAnimation(MenuSprite *sprite, int state, int animation);
int IsTutorialScriptDone(void *script);
void DestructCaseBase(ShopCase *item);
void SetMessageWindowText(void *window, const char *text);
void NNS_SndPlayerStopSeqByPlayerNo(int player, int frames);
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
