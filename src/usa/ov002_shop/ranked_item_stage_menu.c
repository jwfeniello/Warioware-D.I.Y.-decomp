typedef unsigned int u32;
typedef int s32;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
s32 ShowButtonStateAndPlaySound();
s32 LoadRankedItem();
s32 StartStagePlateAnimation();
s32 ChangeView();
s32 RefreshShelfButtons();
s32 RankShopSales();
extern s32 gSaveManager;
extern s32 gSaveWorkBuffer;
extern s32 gShopKind;
s32 UpdateSaveLoad();

/* Step that waits for the save manager to finish loading, then activates
 * the selected entry. */
void LoadRankedItemWhenIdle(ShopScene *scene, void *widget) {
    if (UpdateSaveLoad(&gSaveManager, &gSaveWorkBuffer) == 0) {
        return;
    }
    LoadRankedItem(scene, widget);
}

/* Shelf callback (Shelf.onDrop): unless the shelf is saving, makes
 * the chosen slot the shown entry, refreshes the action buttons when
 * SHOP_FLAG_ITEM_READY is set and, in the game booth, ranks the scores
 * again. The shifts read single bits (shelf.list.flags bit 7, flags bit 3);
 * written as masks they compile differently. */
void OnShelfItemDropped(ShopScene *scene) {
    u32 flag;

    if (((u32) (scene->shelf.list.flags << 0x18) >> 0x1F) != 0) {
        return;
    }
    scene->shownEntry = scene->shelf.selected;
    flag = (u32) (scene->flags << 0x1C) >> 0x1F;
    if (flag != 0) {
        RefreshShelfButtons(scene, flag);
    }
    if (gShopKind != 0) {
        return;
    }
    RankShopSales(scene, gShopKind, scene->shelf.record);
}

/* Button step: presses `button`, sets the entry detail panel's callback,
 * shows the view-2 controls and starts the zoom at 2.0. */
void CloseStageMenu(ShopScene *scene, s32 button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    StartStagePlateAnimation(scene, 0);
    ChangeView(scene, 2, 0);
    scene->zoom = SHOP_ZOOM_2X;
}
