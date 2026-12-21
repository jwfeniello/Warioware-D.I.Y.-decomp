#include "wwdiy/center_exchange.h"

 SetControlVisibility();
#define NOTICE_SPRITES 0x32C4          /* CenterScene.noticeSprites */

/* Shows or hides the three sprites of the clipboard on the top screen: its
 * clip, the boxes of a friend code, and the title. */
void ShowTopNoticeSprites(int scene, int shown) {
    int i;

    i = 0;
    do {
        SetControlVisibility((void *) ((i * (int) sizeof(MenuSprite)) + (scene + NOTICE_SPRITES)), shown);
        i += 1;
    } while (i < 3);
}
