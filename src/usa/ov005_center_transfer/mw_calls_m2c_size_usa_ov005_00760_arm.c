/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideWirelessMarks ov005_02201c78_usa_m2c
#define HideSelectionMarks ov005_02202574_usa_m2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/center_exchange.h"

 SetControlVisibility();
#define WIRELESS_MARKS 0x27A70         /* CenterScene.wirelessMarks */
#define SELECTION_MARKS 0x27EC0        /* CenterScene.selectionMarks */

/* Hides the three wireless marks of the menu cards. */
void HideWirelessMarks(int scene) {
    int i;

    i = 0;
    do {
        SetControlVisibility((i * (int) sizeof(MenuSprite)) + (scene + WIRELESS_MARKS), 0);
        i += 1;
    } while (i < 3);
}

/* Hides the four red frames. */
void HideSelectionMarks(int scene) {
    int i;

    i = 0;
    do {
        SetControlVisibility((i * (int) sizeof(MenuSprite)) + (scene + SELECTION_MARKS), 0);
        i += 1;
    } while (i < 4);
}
