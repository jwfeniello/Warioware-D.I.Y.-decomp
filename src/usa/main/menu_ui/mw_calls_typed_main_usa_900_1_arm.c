/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShelf main_0203d70c_usa_typed
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define __cxa_vec_cleanup target_020b6020
#define gShelfVtable target_020c1d70
#define DestructDisplayContainerBase target_02011b80
#define DestructSoundPlayer target_02005b70
#define DestructShelfMedia target_0203d6e4
#define ReleaseShelf target_0203dc58
/* NAMES END */
#include "wwdiy/menu_ui.h"

extern int gShelfVtable;                /* vtable of Shelf */

void DestructDisplayContainerBase(MenuList *list);
void DestructDisplayContainer(MenuList *list);
void DestructSoundPlayer(void *sound);
void DestructSprite(MenuSprite *sprite);
void DestructShelfMedia(ShelfMedia *media);
void ReleaseShelf(Shelf *shelf);
void __cxa_vec_cleanup(void *array, int count, int size, void (*destruct)());

/* CShelf's destructor: frees what the shelf loaded, then destroys the
 * members, last to first. */
Shelf *DestructShelf(Shelf *shelf) {
    shelf->list.vtable = &gShelfVtable;
    ReleaseShelf(shelf);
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
    DestructDisplayContainerBase(&shelf->list);
    return shelf;
}
