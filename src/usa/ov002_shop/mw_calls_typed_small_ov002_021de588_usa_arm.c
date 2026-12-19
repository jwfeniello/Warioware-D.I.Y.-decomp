/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseStagePlate ov002_021de588_usa_call
#define ConstructStagePlate ov002_021dee1c_usa_call
#define DestructStagePlate ov002_021dee4c_usa_call
#define SetSaveFlag ov002_021dfe10_usa_body
#define HideShopMessage ov002_021e00cc_usa_call
#define ShowShopMessage ov002_021e00f8_usa_call
#define MoveShopSprite ov002_021e194c_usa_call
#define SetShopSpriteTouchArea ov002_021e1958_usa
#define PressHomeOption ov002_021e1db8_usa_call
#define PressBoothOption ov002_021e1df8_usa_call
#define PressRankingEntry ov002_021e22ec_usa_call
#define ShowBoothOptionDisplay ov002_021e5440_usa_call
#define FinishItemPanelClose ov002_021e54ac_usa_call
#define FinishItemPanelOpen ov002_021e54c8_usa_call
#define FinishStagePlateClose ov002_021e556c_usa_call
#define FinishStagePlateOpen ov002_021e5588_usa_call
#define DropStageTile ov002_021e6364_usa_call
#define ResetShopSpriteMotion ov002_021e6690_usa_call
#define PlayShopButtonSound ov002_021e66b0_usa_call
#define HideShopControls ov002_021e751c_usa_call
#define SetControlVisibility target_0200ea20
#define gShopSlot target_021a2cc4
#define FillTilemapRange target_02008e20
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define SetMotionReverse target_0200ee2c
#define gStagePlateVtable target_021f00f8
#define gShopBooth target_021a2bdc
#define gShopOption target_021a2be0
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ReleaseImageBuffer target_01ff8364
#define ConstructPalette target_02007930
#define DestructPalette target_0200794c
#define FreePalette target_020079c0
#define ConstructCase target_020406dc
#define DestructCaseBase target_02040a24
#define ReleaseCase target_02040b74
#define OpenMessageWindow target_02043aa0
#define CloseMessageWindow target_02043ad0
#define PlaySoundEffect target_02005ba4
#define MoveDisplayObjectToObject target_0200f144
#define SlideInBoothOptionDisplay target_021e5b10
#define StartStatRowsDelay target_021e6574
#define StartStageScoresDelay target_021e65b4
#define SelectHomeOption target_021e7ba8
#define SelectBoothOption target_021e7d4c
#define RefreshRankingTabs target_021e832c
/* NAMES END */
#include "wwdiy/shop.h"
#include "wwdiy/save.h"
#include "wwdiy/widget.h"

extern int gStagePlateVtable;        /* CShop::CStagePlate's vtable */
extern int gShopBooth, gShopOption, gShopSlot;

void ConstructImageBuffer(CanvasSurface *image);
void DestructImageBuffer(CanvasSurface *image);
void ReleaseImageBuffer(CanvasSurface *image);
void ConstructPalette(PaletteBuffer *palette);
void DestructPalette(PaletteBuffer *palette);
void FreePalette(PaletteBuffer *palette);
void ConstructCase(ShopCase *item);
void DestructCaseBase(ShopCase *item);
void ReleaseCase(ShopCase *item);
void OpenMessageWindow(void *window, int delay);
void CloseMessageWindow(void *window, int delay);
void PlaySoundEffect(void *player, short sound);
void FillTilemapRange(BgLayer *layer, int cell);
void PushShownMotionKeyframe(void *motion, int time, int animation, int x, int y, int curve);
void ClearMotion(void *motion);
void SetControlVisibility(void *control, int visible);
void SetMotionReverse(void *control, int reverse);
void MoveDisplayObjectToObject(MenuSprite *sprite, MenuSprite *target, int frames, int curve);
void target_021e5390(ShopScene *scene, ShopControl *control);
void SlideInBoothOptionDisplay(ShopScene *scene);
void StartStatRowsDelay(ShopScene *scene);
void StartStageScoresDelay(ShopScene *scene);
void target_021e66b0(ShopScene *scene, MenuSprite *button, int offset);
void SelectHomeOption(ShopScene *scene, int booth, int restore);
void SelectBoothOption(ShopScene *scene, int option, int restore);
void RefreshRankingTabs(ShopScene *scene, int restore);

/* ---- The stage plate (class CShop::CStagePlate) ------------------------ */

/* Frees what the stage plate loaded: the case's data, the palette and the
 * stage pictures. */
void ReleaseStagePlate(ShopStagePlate *plate)
{
    ReleaseCase(&plate->base);
    FreePalette(&plate->palette);
    ReleaseImageBuffer(&plate->stageImages);
}

/* Constructor: a case plus the stage pictures and their palette. */
ShopStagePlate *ConstructStagePlate(ShopStagePlate *plate)
{
    ConstructCase(&plate->base);
    plate->base.vtable = &gStagePlateVtable;
    ConstructImageBuffer(&plate->stageImages);
    ConstructPalette(&plate->palette);
    return plate;
}

/* Destructor. */
ShopStagePlate *DestructStagePlate(ShopStagePlate *plate)
{
    DestructPalette(&plate->palette);
    DestructImageBuffer(&plate->stageImages);
    DestructCaseBase(&plate->base);
    return plate;
}

/* ---- Helpers ------------------------------------------------------------ */

/* Sets or clears bit `bit` of the save's flags (SaveRecord.flags). The shop
 * uses bits 2-8, the new arrivals still to be announced. */
void SetSaveFlag(SaveManager *save, signed char bit, int value)
{
    save->record.flags = save->record.flags & ~(1 << bit) | (value << bit);
}

/* Scene vtable slot 16: takes the shop's message off the screen: the figure
 * beside it (sprites17900[0]) drops below the screen and the message window
 * closes. */
void HideShopMessage(ShopScene *scene)
{
    SetMotionReverse(&scene->sprites17900[0], 1);
    CloseMessageWindow(scene->base.messageWindow, 0);
}

/* Scene vtable slot 17: the figure pops up again and the window opens after 24
 * frames. */
void ShowShopMessage(ShopScene *scene)
{
    SetMotionReverse(&scene->sprites17900[0], 0);
    OpenMessageWindow(scene->base.messageWindow, 24);
}

/* Moves a sprite to (x, y). */
void MoveShopSprite(MenuSprite *sprite, int x, int y)
{
    sprite->x = x;
    sprite->y = y;
}

/* Sets the touch area of a sprite, as half sizes. */
void SetShopSpriteTouchArea(MenuSprite *sprite, int width, int height)
{
    sprite->touchWidth = width;
    sprite->touchHeight = height;
}

/* ---- Press callbacks ---------------------------------------------------- */

/* A booth button of the home view: selects that booth, with its sound,
 * unless it is the selected one. */
void PressHomeOption(ShopScene *scene, MenuSprite *button)
{
    if (gShopBooth != button->id) {
        SelectHomeOption(scene, button->id, 0);
        target_021e66b0(scene, button, 0);
    }
}

/* The same for an option button of a booth. */
void PressBoothOption(ShopScene *scene, MenuSprite *button)
{
    if (gShopOption != button->id) {
        SelectBoothOption(scene, button->id, 0);
        target_021e66b0(scene, button, 0);
    }
}

/* An entry of the sales ranking: selects it unless it is selected already:
 * the cursor (entrySprites[20]) glides to it in 8 frames, and the tabs and
 * the sound follow. */
void PressRankingEntry(ShopScene *scene, MenuSprite *entry)
{
    if (gShopSlot != entry->id) {
        gShopSlot = entry->id;
        MoveDisplayObjectToObject(&scene->entrySprites[20], entry, 8, MOTION_CURVE_EASE_OUT);
        RefreshRankingTabs(scene, 0);
        target_021e66b0(scene, entry, 0);
    }
}

/* ---- Panel animation ends ------------------------------------------------
 * `done` callbacks of the controls that slide the shelf's slot, the item
 * panel and the stage plate. All first hide sub BG1 and clear the control's
 * callbacks (EndPanelSlide). */

/* SHOP_STEP_INIT_SLOT_DISPLAY: the slot slide ended: sets up the slot
 * display. */
void ShowBoothOptionDisplay(ShopScene *scene, ShopControl *control)
{
    target_021e5390(scene, control);
    SlideInBoothOptionDisplay(scene);
}

/* SHOP_STEP_RESET_GLOBAL_54AC: the item panel is closed: clears sub BG1. */
void FinishItemPanelClose(ShopScene *scene, ShopControl *control)
{
    target_021e5390(scene, control);
    FillTilemapRange(&gSubBg1, 0);
}

/* SHOP_STEP_START_STAT_DELAY: the item panel is open: its stat rows follow
 * after a delay. */
void FinishItemPanelOpen(ShopScene *scene, ShopControl *control)
{
    target_021e5390(scene, control);
    StartStatRowsDelay(scene);
}

/* SHOP_STEP_RESET_GLOBAL_556C: the stage plate is closed: clears sub BG1. */
void FinishStagePlateClose(ShopScene *scene, ShopControl *control)
{
    target_021e5390(scene, control);
    FillTilemapRange(&gSubBg1, 0);
}

/* SHOP_STEP_START_SCORE_DELAY: the stage plate is open: the stage's best
 * scores follow after a delay. */
void FinishStagePlateOpen(ShopScene *scene, ShopControl *control)
{
    target_021e5390(scene, control);
    StartStageScoresDelay(scene);
}

/* ---- Sprites ------------------------------------------------------------- */

/* Drops a stage tile by a screen height (192 pixels) within 60 frames, with
 * a bounce. */
void DropStageTile(ShopScene *scene, MenuSprite *tile)
{
    SetControlVisibility(tile, 1);
    ClearMotion(tile->motion);
    PushShownMotionKeyframe(tile->motion, 0, -1, 0, 0, MOTION_CURVE_BOUNCE);
    PushShownMotionKeyframe(tile->motion, 60, -1, 0, 192, MOTION_CURVE_HOLD);
}

/* Ends a sprite's motion and puts it back on its own position. */
void ResetShopSpriteMotion(ShopScene *scene, MenuSprite *sprite)
{
    ClearMotion(sprite->motion);
    sprite->motionX = 0;
    sprite->motionY = 0;
}

/* Plays the press sound of a button's layout record, plus `offset`; none
 * when the record has no sound. */
void PlayShopButtonSound(ShopScene *scene, MenuSprite *button, short offset)
{
    int sound = button->layout->pressSound;

    if (sound != MENU_NO_SOUND)
        PlaySoundEffect(scene->base.sounds[0], sound + offset);
}

/* Hides the controls of every view, before a view shows its own. */
void HideShopControls(ShopScene *scene)
{
    SetControlVisibility(&scene->list275C, 0);
    SetControlVisibility(&scene->homeList, 0);
    SetControlVisibility(&scene->categoryList, 0);
    SetControlVisibility(&scene->optionList, 0);
    SetControlVisibility(&scene->list6954, 0);
    SetControlVisibility(&scene->tabList, 0);
    SetControlVisibility(&scene->entryList, 0);
    SetControlVisibility(&scene->stageList, 0);
    SetControlVisibility(&scene->dialogList, 0);
    SetControlVisibility(&scene->panelList, 0);
    SetControlVisibility(&scene->pairList, 0);
    SetControlVisibility(&scene->actionList, 0);
    SetControlVisibility(&scene->secondaryActionList, 0);
    SetControlVisibility(&scene->statList, 0);
    SetControlVisibility(&scene->scoreList, 0);
    SetControlVisibility(&scene->widget3DC4, 0);
    SetControlVisibility(&scene->itemPanel, 0);
    SetControlVisibility(&scene->stagePlate, 0);
    SetControlVisibility(&scene->shelf, 0);
    SetControlVisibility(&scene->keyboard, 0);
}
