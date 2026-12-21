typedef int s32;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
 PlaceDisplayObjectAt();
 MoveDisplayObjectToObject();
 PlayShopButtonSound();
 RefreshRankingTabs();
 DrawSalesRanking();
extern s32 gShopEntryTab;
extern s32 gShopSlot;

/* Callback of a tab sprite of the entry list: switches to its tab, moves the
 * tab marker (tabSprites[7]) to it and the cursor (entrySprites[20]) to the
 * first entry, then redraws the tabs and the details. */
void MoveMenuEntryCursor(ShopScene *scene, MenuSprite *tab) {
    if (gShopEntryTab == tab->id) {
        return;
    }
    PlayShopButtonSound(scene, tab, 0);
    gShopEntryTab = (s32) tab->id;
    gShopSlot = 0;
    MoveDisplayObjectToObject(&scene->tabSprites[7], tab, 8, 4);
    PlaceDisplayObjectAt(&scene->entrySprites[20], &scene->entrySprites[gShopSlot]);
    RefreshRankingTabs(scene, 0);
    DrawSalesRanking(scene);
}
