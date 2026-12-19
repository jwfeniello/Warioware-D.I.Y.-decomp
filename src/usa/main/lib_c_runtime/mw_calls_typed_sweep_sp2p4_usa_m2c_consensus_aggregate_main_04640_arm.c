/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_020b7478 main_020b7478_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gShelfHandlers target_020c1bf4
#define gShelfButtonLayouts target_020c1dbc
/* NAMES END */
#include "wwdiy/menu_ui.h"

extern SceneCallback gShelfHandlers[]; /* enum ShelfHandler */
extern MenuLayout gShelfButtonLayouts[]; /* enum ShelfButton */

/* The first callback of a layout; a structure copy, as the code has it. The
 * target is volatile to keep the order of the loads and stores. */
typedef struct CallbackWords {
    unsigned int words[2];
} CallbackWords;
#define LAYOUT_CALLBACK(button) (*(volatile CallbackWords *)((unsigned char *)gShelfButtonLayouts + 0x40 * (button) + 0x18))
#define HANDLER(index) (*(const CallbackWords *)((unsigned char *)gShelfHandlers + 8 * (index)))

/* Puts the callbacks of the shelf's buttons into their layouts before main
 * runs: the five page tabs and the arrows. Button 5, the tab marker, has none. */
void __sinit_020b7478(void) {
    LAYOUT_CALLBACK(0) = HANDLER(2);
    LAYOUT_CALLBACK(1) = HANDLER(13);
    LAYOUT_CALLBACK(2) = HANDLER(4);
    LAYOUT_CALLBACK(3) = HANDLER(16);
    LAYOUT_CALLBACK(4) = HANDLER(6);
    LAYOUT_CALLBACK(6) = HANDLER(18);
    LAYOUT_CALLBACK(7) = HANDLER(1);
}
