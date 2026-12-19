/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressCrateFriendTab ov005_021ecc98_usa_m2c
#define SetFooterButton target_0220185c
#define SelectFriendPage target_021ff318
/* NAMES END */
#include "wwdiy/center.h"
void SetFooterButton();
extern int gCenterFriendRow;
int SelectFriendPage();

/* A page tab of the friends' crates (1, 6, 11 ... 46) was pressed: OK waits
 * until a friend is chosen again. */
void PressCrateFriendTab(CenterScene *scene, MenuSprite *tab) {
    int chosen;

    if (SelectFriendPage(scene, tab, 0) == 0) {
        return;
    }
    if (gCenterFriendRow >= 0) {
        chosen = 1;
    } else {
        chosen = 0;
    }
    SetFooterButton(scene, CENTER_BUTTON_OK, chosen, 0);
}
