/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideThemeDetails ov005_021f3c80_usa_context
#define SetStoreSpritePriorities target_021f3acc
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/center.h"
/* The BG priorities, probably: BG0 at 0x64 to BG3 at 0x70 */
#define BG_PRIORITY(n) (*(int *)((unsigned char *)gScreens + 0x64 + (n) * 4))
void SetStoreSpritePriorities();
void target_021f478c(); /* DrawStoreRows */

/* The theme's details are closed: puts the layers of the theme shelf back
 * and draws its rows again. */
void HideThemeDetails(CenterScene *scene) {
    BG_PRIORITY(1) = 0;
    BG_PRIORITY(0) = 1;
    BG_PRIORITY(2) = 2;
    BG_PRIORITY(3) = 3;
    SetStoreSpritePriorities(scene, 0);
    scene->storeListDirty = 1;
    target_021f478c(scene, 1, 1);
}
