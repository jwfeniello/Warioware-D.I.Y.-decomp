/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEventObjectSprite main_0204f500_usa_m2c_abi_sweep_sp2p4_natural
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/event_script.h"

int SetControlVisibility();

/* Shows or hides sprite `which` (enum EventObjectSprite) of an object, if
 * it has that one. The sprites are addressed as the object plus i * 4. */
void ShowEventObjectSprite(EventObject *object, int which, int visible) {
    MenuSprite *sprite;

    if (which < 0) {
        return;
    }
    if (which >= EVENT_OBJECT_SPRITES) {
        return;
    }
    sprite = ((EventObject *)((unsigned char *)object + (which * 4)))->sprites[0];
    if (sprite == 0) {
        return;
    }
    SetControlVisibility(sprite, visible);
}
