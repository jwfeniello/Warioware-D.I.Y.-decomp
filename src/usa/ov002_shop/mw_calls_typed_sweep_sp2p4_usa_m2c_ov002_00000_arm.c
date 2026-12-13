/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveMenuEntryCursor ov002_021e2250_usa_m2c_sweep_sp2p4_byte
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define PlayEntrySoundEffect_021e66b0 target_021e66b0
#define RefreshRankingTabs target_021e832c
#define DrawSalesRanking target_021e8550
/* NAMES END */
typedef int s32;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
 MoveControlToControl();
 MoveSpriteToObjectPos();
 PlayEntrySoundEffect_021e66b0();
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
    PlayEntrySoundEffect_021e66b0(scene, tab, 0);
    gShopEntryTab = (s32) tab->id;
    gShopSlot = 0;
    MoveSpriteToObjectPos(&scene->tabSprites[7], tab, 8, 4);
    MoveControlToControl(&scene->entrySprites[20], &scene->entrySprites[gShopSlot]);
    RefreshRankingTabs(scene, 0);
    DrawSalesRanking(scene);
}
