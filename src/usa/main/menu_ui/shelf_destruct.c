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
