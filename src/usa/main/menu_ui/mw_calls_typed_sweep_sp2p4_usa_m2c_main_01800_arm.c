/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShelf main_0203d70c_usa_m2c_sweep_sp2p4_byte
#define DestructShelfDeleting main_0203d7c8_usa_m2c_sweep_sp2p4_byte
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define __cxa_vec_cleanup target_020b6020
#define DestructSoundPlayer target_02005b70
#define DestructDisplayContainerBase target_02011b80
#define ReleaseShelf target_0203dc58
#define DestructShelfMedia target_0203d6e4
#define gShelfVtable target_020c1d70
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/menu_ui.h"

void OperatorDelete_02002878();
void DestructSoundPlayer();
void DestructDisplayContainerBase();
void DestructSprite();
void DestructDisplayContainer();
void ReleaseShelf();
void __cxa_vec_cleanup();
int DestructShelfMedia();
extern int gShelfVtable;        /* CShelf's vtable */

/* Destroys a shelf (CShelf): releases what it loaded, then its members in
 * reverse order of construction. */
Shelf *DestructShelf(Shelf *shelf) {
    shelf->list.vtable = &gShelfVtable;
    ReleaseShelf();
    DestructSoundPlayer(shelf->sound);
    DestructSprite(&shelf->slotMark);
    DestructSprite(&shelf->extraSlotButton);
    DestructSprite(&shelf->sprite9534);
    __cxa_vec_cleanup(shelf->buttons, SHELF_BUTTONS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&shelf->buttonList);
    DestructDisplayContainer(&shelf->strip);
    DestructSprite(&shelf->originMark);
    DestructSprite(&shelf->slotCursor);
    __cxa_vec_cleanup(shelf->media, SHELF_ITEMS, sizeof(ShelfMedia), DestructShelfMedia);
    DestructDisplayContainerBase(shelf);
    return shelf;
}

/* The same, and frees the shelf (the deleting destructor). */
Shelf *DestructShelfDeleting(Shelf *shelf) {
    shelf->list.vtable = &gShelfVtable;
    ReleaseShelf();
    DestructSoundPlayer(shelf->sound);
    DestructSprite(&shelf->slotMark);
    DestructSprite(&shelf->extraSlotButton);
    DestructSprite(&shelf->sprite9534);
    __cxa_vec_cleanup(shelf->buttons, SHELF_BUTTONS, sizeof(MenuSprite), DestructSprite);
    DestructDisplayContainer(&shelf->buttonList);
    DestructDisplayContainer(&shelf->strip);
    DestructSprite(&shelf->originMark);
    DestructSprite(&shelf->slotCursor);
    __cxa_vec_cleanup(shelf->media, SHELF_ITEMS, sizeof(ShelfMedia), DestructShelfMedia);
    DestructDisplayContainerBase(shelf);
    OperatorDelete_02002878(shelf);
    return shelf;
}
