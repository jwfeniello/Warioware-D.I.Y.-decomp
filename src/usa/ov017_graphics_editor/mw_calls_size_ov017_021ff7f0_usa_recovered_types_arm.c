/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsObjectAnimationEditLocked ov017_021ff7f0_usa_recovered_types
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsAppState gSaveManagerHigh;
extern s32 gEditLock; /* edit lock: 0 none, 1 everything, else per item */

/* Lock bytes in the microgame data: one per object, then one per object
 * animation (object * 4 + animation). */
#define OBJECT_LOCKS 0xB8FC
#define ANIMATION_LOCKS 0xB90B

/* Returns 1 when animation (object, animation) may not be edited: never
 * under edit lock 0, always under lock 1, otherwise when the object's or
 * the animation's lock byte is set. The first argument is not used. */
s32 IsObjectAnimationEditLocked(s32 unused, s32 object, s32 animation) {
    if (gEditLock == 0) {
        return 0;
    }
    if (gEditLock == 1) {
        return 1;
    }
    if ((gSaveManagerHigh.game + object)[OBJECT_LOCKS] != 0) {
        return 1;
    }
    if ((gSaveManagerHigh.game + object * 4 + animation)[ANIMATION_LOCKS] != 0) {
        return 1;
    }
    return 0;
}
