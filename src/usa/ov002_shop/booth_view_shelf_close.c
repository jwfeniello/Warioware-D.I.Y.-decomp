typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"

/* Declared without prototypes, as the matched code was compiled. */
s32 PlaySoundEffect();
s32 SetControlVisibility();
s32 SetEntryAnimation();
s32 ClearShelfSlot();
s32 ShowButtonStateAndPlaySound();
s32 WriteShelfRecord();
s32 StartSlotWidgetSlide();
s32 SetSelectedEntryPanelCallback();
s32 ChangeView();
s32 SetUpShopShelf();
s32 SetUpShelfView();
s32 StartMenuZoom();
s32 StopPreviewMusic();
extern signed char target_0219f010[];   /* [0xD3]: probably "busy", set while a song preview or the saving window runs */
extern SaveManagerHigh gSaveManagerHigh;
extern s32 gShopOption;
extern s32 gShopKind;
extern s32 gShopShelfPage;
extern s32 gShopSlot;
extern u8 target_021a2b68;

/* Button step (OpenBoothOptionView): hides the category and option
 * lists, starts the slot transition, shows the controls of view
 * 5 + gShopOption and zooms the main screen from 2.0 to 1.0. */
/* Older version, not used by the build: the current source of this function is src/usa/ov002_shop/open_booth_option_view.c. */
void OpenBoothOptionView(ShopScene *scene, s32 button) {
    scene->flags |= SHOP_FLAG_04;
    scene->flags2 &= ~SHOP_FLAG2_PANEL_PAGE;
    SetEntryAnimation(&scene->panelSprites[1], 0U, 0U);
    SetControlVisibility(&scene->categoryList, 0);
    SetControlVisibility(&scene->optionList, 0);
    StartSlotWidgetSlide(scene, 0);
    ChangeView(scene, gShopOption + 5, 0);
    StartMenuZoom(scene, SHOP_ZOOM_2X, SHOP_ZOOM_1X, 3);
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
}

/* Button step: presses `button`, shows the view-2 controls and has the
 * shelf save (its flag SHOP_SHELF_SAVING stays set meanwhile); stops the
 * shop music and sets the zoom to 2.0. */
void CloseShopShelf(ShopScene *scene, s32 button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    SetSelectedEntryPanelCallback(scene, 0);
    ChangeView(scene, 2, 0);
    WriteShelfRecord(&scene->shelf);
    scene->shelf.list.flags |= SHOP_SHELF_SAVING;
    scene->zoom = SHOP_ZOOM_2X;
    scene->musicPlaying = 0;
    StopPreviewMusic(scene, 0x10);
    if (target_021a2b68 != 0) {
        target_0219f010[0xD3] = 0;
    }
}

/* Clears the chosen shelf cell (ClearShelfSlot on the save data of
 * gShopKind), saves, marks the save dirty and refreshes the shelf and its
 * actions; keeps the shelf page in gShopShelfPage. */
void DeleteShelfItem(ShopScene *scene) {
    gShopSlot = 0;
    gShopShelfPage = scene->shelf.page;
    ClearShelfSlot(scene->shelf.record, gShopKind, scene->shelf.selected);
    WriteShelfRecord(&scene->shelf);
    gSaveManagerHigh.dirty = 1;
    SetUpShopShelf(scene, 1, 0, 1);
    SetUpShelfView(scene, 0, 0U);
    PlaySoundEffect(scene->base.sounds[0], 0x24);
}
