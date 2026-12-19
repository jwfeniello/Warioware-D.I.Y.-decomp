/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpShopShelf ov002_021e72a0_usa_field_access
#define SetUpShelf target_0203f134
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/shop.h"

/* func_0203f134: sets the shelf up (copies the save record into its copy,
 * sets its source, selected slot and page, ...). */
s32 SetUpShelf();
/* Read at byte offsets 0x4C and 0x50: the pair {0, SHELF_SOURCE_ITEMS} at
 * data_ov002_021ed298, the shelf source of options 0 and 1. */
extern s32 target_021ed24c;
extern s32 gShopOption;
extern s32 gShopKind;
extern s32 gShopEntryMode;
extern s32 gShopShelfPage;
extern s32 gShopSlot;
u32 SetControlVisibility();

/* Sets the shelf up for the booth's option (OpenBoothOption, the
 * start routine): option 0 shows the player's own items, 1 the built-in
 * ones (another option is taken as 0). The shelf (Shelf of
 * wwdiy/menu_ui.h) gets extraSlotEnabled = `extraSlot` (sprite9534 shown
 * with it), dragEnabled for own items outside entry mode 2, and kind =
 * gShopKind; then func_0203f134 loads it at gShopSlot and gShopShelfPage
 * with the rack tilemap. `setupArg6` and `setupArg5` are passed on. */
void SetUpShopShelf(ShopScene *scene, s32 setupArg6, u32 extraSlot, s32 setupArg5) {
    s32 sources[2];   /* per booth option: which creations the shelf shows (Shelf.source) */

    s8 dragEnabled;

    if ((gShopOption < 0) || (gShopOption >= 2)) {
        gShopOption = 0;
    }
    sources[0] = (&target_021ed24c)[0x4C / 4];
    sources[1] = (&target_021ed24c)[0x50 / 4];
    scene->shelf.extraSlotEnabled = extraSlot;
    /* Shelf.sprite9534 as a literal offset: &shelf->sprite9534 compiles
     * differently. */
    SetControlVisibility((u8 *)scene + 0x2165C, scene->shelf.extraSlotEnabled);
    dragEnabled = (gShopOption == 0) && (gShopEntryMode != 2);
    scene->shelf.dragEnabled = dragEnabled;
    scene->shelf.kind = gShopKind;
    SetUpShelf(&scene->shelf, sources[gShopOption], gShopSlot, gShopShelfPage,
                    &scene->rackTilemap, setupArg5, setupArg6, 0);
}
