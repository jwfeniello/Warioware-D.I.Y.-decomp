/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpShopShelf ov002_021e72a0_usa_field_access
#define SetUpShelf target_0203f134
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

/* func_0203f134: sets the shelf up (copies the save record into its copy,
 * sets its source, selected slot and page, ...). */
M2C_UNK SetUpShelf();
/* Read at byte offsets 0x4C and 0x50: the pair {0, SHELF_SOURCE_ITEMS} at
 * data_ov002_021ed298, the shelf source of options 0 and 1. */
extern M2C_UNK target_021ed24c;
extern s32 gShopOption;
extern s32 gShopKind;
extern s32 gShopEntryMode;
extern s32 gShopShelfPage;
extern s32 gShopSlot;
u32 SetControlVisibility();

/* Sets the shelf up for the booth's option (FocusSelectedMenuSlot, the
 * start routine): option 0 shows the player's own items, 1 the built-in
 * ones (another option is taken as 0). The shelf (Shelf of
 * wwdiy/menu_ui.h) gets extraSlotEnabled = `extraSlot` (sprite9534 shown
 * with it), dragEnabled for own items outside entry mode 2, and kind =
 * gShopKind; then func_0203f134 loads it at gShopSlot and gShopShelfPage
 * with the rack tilemap. `setupArg6` and `setupArg5` are passed on. */
void SetUpShopShelf(ShopScene *scene, s32 setupArg6, u32 extraSlot, s32 setupArg5) {
    struct {
        s32 sp10;
        s32 sp14;
    } sources;

    s8 dragEnabled;

    if (((s32) gShopOption < 0) || ((s32) gShopOption >= 2)) {
        gShopOption = 0;
    }
    sources.sp10 = M2C_FIELD(&target_021ed24c, s32 *, 0x4C);
    sources.sp14 = M2C_FIELD(&target_021ed24c, s32 *, 0x50);
    ((Shelf *)&scene->shelf)->extraSlotEnabled = extraSlot;
    /* Shelf.sprite9534 as a literal offset: &shelf->sprite9534 compiles
     * differently. */
    SetControlVisibility((u8 *)scene + 0x2165C, ((Shelf *)&scene->shelf)->extraSlotEnabled);
    if ((gShopOption == 0) && (gShopEntryMode != 2)) {
        dragEnabled = 1;
    } else {
        dragEnabled = 0;
    }
    ((Shelf *)&scene->shelf)->dragEnabled = dragEnabled;
    ((Shelf *)&scene->shelf)->kind = (s32) gShopKind;
    SetUpShelf(&scene->shelf, (&sources.sp10)[gShopOption], gShopSlot, gShopShelfPage,
                    &scene->rackTilemap, setupArg5, setupArg6, 0);
}
