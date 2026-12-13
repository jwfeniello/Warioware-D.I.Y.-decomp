/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnPreviewDoneActivateEntry ov002_021e494c_usa_m2c
#define RefreshRecordMenuActions ov002_021e2e2c_usa_m2c
#define InitEntryDetailPanel ov002_021e3adc_usa_m2c
#define ActivateButtonAndPlaySound target_02037bd4
#define LoadRankedItem target_021e49c0
#define StartStagePlateAnimation target_021e5e4c
#define ChangeView target_021e647c
#define RefreshShelfButtons target_021ea33c
#define SortMenuEntriesByScore target_021eb5e4
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define UpdateSaveLoad target_0202c054
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"

/* Declared without prototypes, as the matched code was compiled. */
 ActivateButtonAndPlaySound();
 LoadRankedItem();
 StartStagePlateAnimation();
 ChangeView();
 RefreshShelfButtons();
 SortMenuEntriesByScore();
extern M2C_UNK gSaveManager;
extern M2C_UNK gSaveWorkBuffer;
extern s32 gShopKind;
s32 UpdateSaveLoad();

/* Step that waits for the save manager to finish loading, then activates
 * the selected entry. */
void OnPreviewDoneActivateEntry(ShopScene *scene, void *widget) {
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
void RefreshRecordMenuActions(ShopScene *scene) {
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
    SortMenuEntriesByScore(scene, gShopKind, scene->shelf.record);
}

/* Button step: presses `button`, sets the entry detail panel's callback,
 * shows the view-2 controls and starts the zoom at 2.0. */
void InitEntryDetailPanel(ShopScene *scene, M2C_UNK button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    StartStagePlateAnimation(scene, 0);
    ChangeView(scene, 2, 0);
    scene->zoom = SHOP_ZOOM_2X;
}
