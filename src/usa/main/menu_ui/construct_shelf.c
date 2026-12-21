#include "wwdiy/menu_ui.h"

/* Callbacks are copied as two words. */
typedef struct { unsigned int word[2]; } CallbackWords;
#define CLEAR_CALLBACK(callback) (*(CallbackWords *)&(callback) = *(const CallbackWords *)&gNoCallback)
extern int gNoCallback;
extern int gShelfVtable;        /* CShelf's vtable */
int DestructSprite(void *);
int DestructShelfMedia(void *);
void *ConstructSoundPlayer(void *);
void *ConstructDisplayContainer(void);
void *ConstructDisplayContainerB(void *);
void *ConstructSpriteB(void *);
void *ConstructShelfMedia(void *);
void __cxa_vec_ctor(void *, int count, int size, void *constructor, void *destructor);

/* Builds a shelf (C++ class CShelf): nothing selected, dragging allowed,
 * the extra slot off. LoadShelf and SetUpShelf do the rest. */
Shelf *ConstructShelf(Shelf *shelf) {
    ConstructDisplayContainer();
    shelf->list.vtable = &gShelfVtable;
    __cxa_vec_ctor(shelf->media, SHELF_ITEMS, sizeof(ShelfMedia), ConstructShelfMedia, DestructShelfMedia);
    ConstructSpriteB(&shelf->slotCursor);
    ConstructSpriteB(&shelf->originMark);
    ConstructDisplayContainerB(&shelf->strip);
    ConstructDisplayContainerB(&shelf->buttonList);
    __cxa_vec_ctor(shelf->buttons, SHELF_BUTTONS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&shelf->sprite9534);
    ConstructSpriteB(&shelf->extraSlotButton);
    ConstructSpriteB(&shelf->slotMark);
    ConstructSoundPlayer(shelf->sound);
    shelf->cells = 0;
    shelf->animations = 0;
    shelf->firstTile = 0;
    shelf->unknownE4 = 0;
    shelf->kind = 0;
    shelf->source = 0;
    shelf->page = 0;
    shelf->selected = SHELF_NO_SLOT;
    shelf->hoverSlot = SHELF_NO_SLOT;
    shelf->pageCount = 0;
    shelf->unknown999C = 0;
    shelf->extraSlotEnabled = 0;
    shelf->dragEnabled = 1;
    shelf->unknown99A0 = 0;
    shelf->unknown99A1 = 0;
    shelf->dragFrames = 0;
    shelf->hoverTimer = 0;
    shelf->unknown99A4 = 0;
    shelf->hoverButton = 0;
    shelf->showSlotMark = 0;
    CLEAR_CALLBACK(shelf->onLoadStart);
    CLEAR_CALLBACK(shelf->onPageChange);
    CLEAR_CALLBACK(shelf->onLoaded);
    CLEAR_CALLBACK(shelf->onDrop);
    shelf->record = 0;
    return shelf;
}
