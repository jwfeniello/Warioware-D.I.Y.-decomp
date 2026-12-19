/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SettleShelfItemInExtraSlot main_02040604_usa_angr
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define gNoCallback target_020bfc00
#define gShelfHandlers target_020c1bf4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef unsigned short u16;

extern MenuSprite *__dynamic_cast();
/* RTTI of the control classes (__dynamic_cast to CSprite). */
extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCSprite;
extern SceneCallback gNoCallback;
extern SceneCallback gShelfHandlers[];   /* the shelf's callback table, enum ShelfHandler */

/* Done callback of a shelf item that has slid into the extra slot
 * (SHELF_HANDLER_SETTLE_EXTRA): puts it back to OAM priority 0, clears the
 * callback and gives it the extra slot's step (SHELF_HANDLER_EXTRA_SLOT_STEP). */
void SettleShelfItemInExtraSlot(unsigned int shelf, MenuSprite *item)
{
    MenuSprite *sprite;

    sprite = item;
    if (item)
        sprite = __dynamic_cast(sprite, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -0x1);
    sprite->attributes &= ~SCENE_SPRITE_PRIORITY_MASK;
    item->done = gNoCallback;
    item->step = gShelfHandlers[SHELF_HANDLER_EXTRA_SLOT_STEP];
}
