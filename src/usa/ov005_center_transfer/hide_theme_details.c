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
