/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMask main_02045da8_usa_m2c_sweep_sp2p4_byte
#define DeleteMask main_02045df8_usa_m2c_sweep_sp2p4_byte
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/menu_ui.h"

void OperatorDelete_02002878();
void DestroySoundHandle();
void DestroyMemberAt20();
extern int target_020c2244;        /* CMask's vtable */

/* Destroys a mask (CMask): stops the per-line transfer of its rows. */
MenuMask *DestructMask(MenuMask *mask) {
    mask->vtable = &target_020c2244;
    gMenuDisplayWindows.transferOn = 0;
    gMenuDisplayWindows.transferSource = 0;
    gMenuDisplayWindows.transferTarget = 0;
    gMenuDisplayWindows.transferMode = 0;
    gMenuDisplayWindows.transfer259 = 1;
    DestroySoundHandle(mask->sound);
    DestroyMemberAt20(mask->motion);
    return mask;
}

/* The same, and frees the mask (the deleting destructor). */
MenuMask *DeleteMask(MenuMask *mask) {
    mask->vtable = &target_020c2244;
    gMenuDisplayWindows.transferOn = 0;
    gMenuDisplayWindows.transferSource = 0;
    gMenuDisplayWindows.transferTarget = 0;
    gMenuDisplayWindows.transferMode = 0;
    gMenuDisplayWindows.transfer259 = 1;
    DestroySoundHandle(mask->sound);
    DestroyMemberAt20(mask->motion);
    OperatorDelete_02002878(mask);
    return mask;
}
