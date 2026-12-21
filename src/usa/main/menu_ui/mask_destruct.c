#include "wwdiy/menu_ui.h"

void OperatorDelete_02002878();
void DestructSoundPlayer();
void DestructMotion();
extern int vtable_CMask;        /* CMask's vtable */

/* Destroys a mask (CMask): stops the per-line transfer of its rows. */
MenuMask *DestructMask(MenuMask *mask) {
    mask->vtable = &vtable_CMask;
    gMenuDisplayWindows.transferOn = 0;
    gMenuDisplayWindows.transferSource = 0;
    gMenuDisplayWindows.transferTarget = 0;
    gMenuDisplayWindows.transferMode = 0;
    gMenuDisplayWindows.transfer259 = 1;
    DestructSoundPlayer(mask->sound);
    DestructMotion(mask->motion);
    return mask;
}

/* The same, and frees the mask (the deleting destructor). */
MenuMask *DeleteMask(MenuMask *mask) {
    mask->vtable = &vtable_CMask;
    gMenuDisplayWindows.transferOn = 0;
    gMenuDisplayWindows.transferSource = 0;
    gMenuDisplayWindows.transferTarget = 0;
    gMenuDisplayWindows.transferMode = 0;
    gMenuDisplayWindows.transfer259 = 1;
    DestructSoundPlayer(mask->sound);
    DestructMotion(mask->motion);
    OperatorDelete_02002878(mask);
    return mask;
}
