/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructShelfMedia main_0203d4f4_usa_RecoveredRoutine
#define gShelfMediaVtable target_020c1d28
#define ConstructSprite target_02011718
/* NAMES END */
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
    media->bit0 = 0;
    media->bits1 = 0;
    media->bit3 = 0;
    media->special = 0;
    media->bit5 = 0;
    media->bit6 = 0;
    media->unknown173 = 0;
    return media;
}
