/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragShelfItem main_0203ed08_usa_Function
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
#define FindShelfSlotAt target_0204037c
#define PlaySoundEffect target_02005ba4
#define MoveShelfSlotCursor target_0203ff2c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;

extern "C" {
s32 GetDisplayObjectX(void *control);
s32 GetDisplayObjectY(void *control);
/* The slot under a control's position, or SHELF_NO_SLOT. */
s32 FindShelfSlotAt(Shelf *shelf, MenuSprite *item);
void PlaySoundEffect(u8 *sound, s32 id);
void MoveShelfSlotCursor(Shelf *shelf, s32 slot);
}

/* The dragged item's step (SHELF_HANDLER_DRAG), every frame: offsets the
 * item by its parent's position so it stays where the touch is, finds the
 * slot under it, plays SHELF_SOUND_HOVER when that slot changed and moves
 * the slot cursor there. */
extern "C" void DragShelfItem(Shelf *shelf, MenuSprite *item)
{
    s32 old = shelf->hoverSlot;
    s32 x = 0;
    s32 y = 0;
    if (item->parent != 0) {
        x = GetDisplayObjectX(item->parent);
        y = GetDisplayObjectY(item->parent);
    }
    item->x = -x;
    item->y = -y;
    shelf->hoverSlot = FindShelfSlotAt(shelf, item);
    if (shelf->hoverSlot != old) {
        PlaySoundEffect(shelf->list.sound, SHELF_SOUND_HOVER);
    }
    MoveShelfSlotCursor(shelf, shelf->hoverSlot);
}
