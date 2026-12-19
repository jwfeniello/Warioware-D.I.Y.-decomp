/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTopNoticeSprites ov005_021fa520_usa_m2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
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
