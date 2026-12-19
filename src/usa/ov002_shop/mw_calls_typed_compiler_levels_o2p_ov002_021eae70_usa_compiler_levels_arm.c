/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowStatPanel ov002_021eae70_usa_compiler_levels
#define SetControlVisibility target_0200ea20
#define gSaveManager target_021a2d24
#define AnimateEntryScoreWidget target_021e65f4_a3
#define DrawStatPanelScores target_021ea950
#define DrawStatPanelSales target_021eab08
#define gNoCallback target_020bfc00
/* NAMES END */
typedef int s32;
#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;
extern s32 gShopView;
extern s32 gShopKind;
extern s32 gShopEntryMode;
extern s32 gSaveManager;
void AnimateEntryScoreWidget(void *, s32, s32);
void SetControlVisibility(void *, s32);
void DrawStatPanelScores(void *, s32 *);
void DrawStatPanelSales(void *, s32 *);

/* Shows (`show`) or hides the stat panel of the chosen game. Only for the
 * game kind: clears the stat list's step, in entry mode 0 shows the list
 * and animates it in or out (AnimateEntryScoreWidget); when shown, hides
 * statSprites[1]-[15] and draws the page of flags2 bit 1
 * (DrawStatPanelSales or DrawStatPanelScores) from the save the shelf
 * shows in view 4 (Shelf.record) or gSaveManager otherwise, and
 * sets flags bit 7 (the stat panel is shown); otherwise clears bit 7. For
 * the other kinds the list is hidden and bit 7 cleared. */
void ShowStatPanel(ShopScene *scene, s32 show) {
    s32 *save;
    s32 i;

    scene->statList.step = gNoCallback;
    if (gShopKind == 0) { /* SAVE_KIND_GAME */
        if (gShopEntryMode == 0) {
            SetControlVisibility(&scene->statList, 1);
            AnimateEntryScoreWidget(scene, &scene->statList, show);
        }
        if (show != 0) {
            i = 1;
            do {
                SetControlVisibility(&scene->statSprites[i], 0);
                i += 1;
            } while (i < 0x10);
            if (gShopView == SHOP_VIEW_SHELF) {
                save = (s32 *) scene->shelf.record;
            } else {
                save = &gSaveManager;
            }
            if (SHOP_FLAG2_BITS(scene)->panelPage != 0) {
                DrawStatPanelSales(scene, save);
            } else {
                DrawStatPanelScores(scene, save);
            }
            scene->flags |= SHOP_FLAG_STATS_SHOWN;
            return;
        }
        scene->flags &= ~SHOP_FLAG_STATS_SHOWN;
        return;
    }
    SetControlVisibility(&scene->statList, 0);
    scene->flags &= ~SHOP_FLAG_STATS_SHOWN;
}
