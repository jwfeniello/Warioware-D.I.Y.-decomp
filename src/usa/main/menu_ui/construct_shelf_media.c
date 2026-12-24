#include "wwdiy/menu_ui.h"
extern int gShelfMediaVtable;       /* the vtable of CShelf::CMedia */
/* The sprite (CSprite) constructor. */
void ConstructSprite();

/* Constructor of a shelf item (CShelf::CMedia): builds the sprite, sets
 * the class's vtable and clears the item's own fields. */
void * ConstructShelfMedia(ShelfMedia *media) {
    ConstructSprite();
    media->sprite.vtable = &gShelfMediaVtable;
    media->color = 0;
    media->accentColor = 0;
    media->owned = 0;
    media->lock = 0;
    media->isNew = 0;
    media->special = 0;
    media->unplayed = 0;
    media->bit6 = 0;
    media->unknown173 = 0;
    return media;
}
