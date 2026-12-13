/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuSlotZoomButton ov002_021e3768_usa_m2c_sweep_sp2p4_byte
#define SaveSelectedEntryAndRefresh ov002_021e3ea4_usa_m2c_sweep_sp2p4_byte
#define SaveMenuAndClearTileCell ov002_021e45d8_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define ClearTileCellAndUpdate target_02028b6c
#define ActivateButtonAndPlaySound target_02037bd4
#define WriteShelfRecord target_020401b0
#define ChangeView target_021e647c
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define StartSlotWidgetSlide target_021e59cc
#define SetSelectedEntryPanelCallback target_021e5c04
#define SetUpShopShelf target_021e72a0
#define SetUpShelfView target_021e97e8
#define StartMenuZoom target_021eb2c8
#define SetBgLayersVisibility_021ecc44 target_021ecc44
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

/* Declared without prototypes, as the matched code was compiled. */
 PlaySoundEffect();
 SetControlVisibility();
 SetEntryAnimation();
 ClearTileCellAndUpdate();
 ActivateButtonAndPlaySound();
 WriteShelfRecord();
 StartSlotWidgetSlide();
 SetSelectedEntryPanelCallback();
 ChangeView();
 SetUpShopShelf();
 SetUpShelfView();
 StartMenuZoom();
 SetBgLayersVisibility_021ecc44();
extern M2C_UNK target_0219f010;
extern SaveManagerHigh gSaveManagerHigh;
extern s32 gShopOption;
extern s32 gShopKind;
extern s32 gShopShelfPage;
extern s32 gShopSlot;
extern u8 target_021a2b68;

/* Button step (HandleMenuSlotZoomButton): hides the category and option
 * lists, starts the slot transition, shows the controls of view
 * 5 + gShopOption and zooms the main screen from 2.0 to 1.0. */
/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov002_usa_0_1_arm.c. */
void HandleMenuSlotZoomButton(ShopScene *scene, M2C_UNK button) {
    scene->flags = (u8) (scene->flags | SHOP_FLAG_04);
    scene->flags2 = (u8) (scene->flags2 & ~SHOP_FLAG2_PANEL_PAGE);
    SetEntryAnimation(&scene->panelSprites[1], 0U, 0U);
    SetControlVisibility(&scene->categoryList, 0);
    SetControlVisibility(&scene->optionList, 0);
    StartSlotWidgetSlide(scene, 0);
    ChangeView(scene, gShopOption + 5, 0);
    StartMenuZoom(scene, SHOP_ZOOM_2X, SHOP_ZOOM_1X, 3);
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
}

/* Button step: presses `button`, shows the view-2 controls and has the
 * shelf save (its flag SHOP_SHELF_SAVING stays set meanwhile); stops the
 * shop music and sets the zoom to 2.0. */
void SaveSelectedEntryAndRefresh(ShopScene *scene, M2C_UNK button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    SetSelectedEntryPanelCallback(scene, 0);
    ChangeView(scene, 2, 0);
    WriteShelfRecord(&scene->shelf);
    scene->shelf.list.flags = (u8) (scene->shelf.list.flags | SHOP_SHELF_SAVING);
    scene->zoom = SHOP_ZOOM_2X;
    scene->musicPlaying = 0;
    SetBgLayersVisibility_021ecc44(scene, 0x10);
    if (target_021a2b68 != 0) {
        M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    }
}

/* Clears the chosen shelf cell (ClearTileCellAndUpdate on the save data of
 * gShopKind), saves, marks the save dirty and refreshes the shelf and its
 * actions; keeps the shelf page in gShopShelfPage. */
void SaveMenuAndClearTileCell(ShopScene *scene) {
    gShopSlot = 0;
    gShopShelfPage = scene->shelf.page;
    ClearTileCellAndUpdate(scene->shelf.record, gShopKind, scene->shelf.selected);
    WriteShelfRecord(&scene->shelf);
    gSaveManagerHigh.dirty = 1;
    SetUpShopShelf(scene, 1, 0, 1);
    SetUpShelfView(scene, 0, 0U);
    PlaySoundEffect(scene->base.sounds[0], 0x24);
}
