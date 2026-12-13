/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowStatPanel ov002_021eae70_usa_compiler_levels
#define SetControlVisibility target_0200ea20
#define gSaveManager target_021a2d24
#define AnimateEntryScoreWidget target_021e65f4_a3
#define DrawStatPanelScores target_021ea950
#define DrawStatPanelSales target_021eab08
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"

extern M2C_UNK gNoCallback;
extern s32 gShopView;
extern s32 gShopKind;
extern s32 gShopEntryMode;
extern s32 gSaveManager;
void AnimateEntryScoreWidget(void *, s32, s32);
void SetControlVisibility(void *, s32);
void DrawStatPanelScores(void *, M2C_UNK *);
void DrawStatPanelSales(void *, M2C_UNK *);

/* Shows (`show`) or hides the stat panel of the chosen game. Only for the
 * game kind: clears the stat list's step, in entry mode 0 shows the list
 * and animates it in or out (AnimateEntryScoreWidget); when shown, hides
 * statSprites[1]-[15] and draws the page of flags2 bit 1
 * (DrawStatPanelSales or DrawStatPanelScores) from the save the shelf
 * shows in view 4 (Shelf.record) or gSaveManager otherwise, and
 * sets flags bit 7 (the stat panel is shown); otherwise clears bit 7. For
 * the other kinds the list is hidden and bit 7 cleared. The scene comes
 * in as a void pointer and its sprites are addressed as integers, as the
 * matched code was written. */
void ShowStatPanel(void *self, s32 show) {
    ShopScene *scene = self;
    s32 *save;
    s32 i;

    {
        struct CopyPair4 { s32 first, second; };
        *(struct CopyPair4 *)&scene->statList.step = *(const struct CopyPair4 *)&gNoCallback;
    }
    if (gShopKind == 0) { /* SAVE_KIND_GAME */
        if (gShopEntryMode == 0) {
            SetControlVisibility(self + 0x1107C, 1);
            AnimateEntryScoreWidget(self, (s32) (self + 0x1107C), show);
        }
        if (show != 0) {
            i = 1;
            do {
                /* statSprites[i] */
                SetControlVisibility((void *) ((i * 0x170) + (s32) (self + 0x11154)), 0);
                i += 1;
            } while (i < 0x10);
            if (gShopView == SHOP_VIEW_SHELF) {
                save = (s32 *) scene->shelf.record;
            } else {
                save = &gSaveManager;
            }
            if (SHOP_FLAG2_BITS(scene)->panelPage != 0) {
                DrawStatPanelSales(self, save);
            } else {
                DrawStatPanelScores(self, save);
            }
            scene->flags = (u8) (scene->flags | SHOP_FLAG_STATS_SHOWN);
            return;
        }
        scene->flags = (u8) (scene->flags & ~SHOP_FLAG_STATS_SHOWN);
        return;
    }
    SetControlVisibility(self + 0x1107C, 0);
    scene->flags = (u8) (scene->flags & ~SHOP_FLAG_STATS_SHOWN);
}
