/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowHeldSpriteNormal main_0200fa60_usa_recovered_types
#define SetEntryAnimation target_02011960
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
/* NAMES END */
#include "wwdiy/display.h"

void SetEntryAnimation(DisplaySpriteControl *sprite, int state, int offset);
/* The typeinfo objects of CDisplayObject and CSprite (__dynamic_cast). */
extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCSprite;
extern DisplaySpriteControl *__dynamic_cast(DisplayObject *object, int *from, int *to, int hint);

/* A touch callback (receiver, object): when the object is held and is a
 * CSprite, shows the animation of layout state `id` (SetEntryAnimation
 * offset 0), probably its normal look; the counterpart of
 * EnableCastSpriteFlag. */
void ShowHeldSpriteNormal(void *receiver, DisplayObject *object) {
    DisplaySpriteControl *sprite;

    if (!object->flags21.held) {
        return;
    }
    sprite = (DisplaySpriteControl *) object;
    if (object != 0) {
        sprite = __dynamic_cast(object, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (sprite == 0) {
        return;
    }
    SetEntryAnimation(sprite, object->id, 0);
}
