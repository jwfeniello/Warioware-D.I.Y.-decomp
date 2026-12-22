#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/ov005_center_transfer.h"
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
