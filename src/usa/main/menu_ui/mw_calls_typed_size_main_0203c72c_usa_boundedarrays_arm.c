/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateKeyboardPageTabs main_0203c72c_usa_boundedarrays
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/menu_ui.h"

#define KEYBOARD_PAGE_TABS 0x6450      /* Keyboard.pageTabs */
#define SPRITE_SIZE 0x170
#define SPRITE_IMAGE 0xC8              /* MenuSprite.image */

int SetSpriteAnimationIndex();
int SetControlVisibility();

/* Shows the page tabs in KEYBOARD_LAYOUT_FULL (0) only, and gives tab i
 * animation 10 + 2i, the current page's tab 11 + 2i (selected).
 *
 * The tabs are addressed by byte offsets and their addresses are
 * computed as integers, as the retail code does; written with the Keyboard type
 * (keyboard->pageTabs[i].image) the compiler shares the address
 * computations and allocates registers differently. */
void UpdateKeyboardPageTabs(void *keyboard) {
    struct Tabs { u8 before[KEYBOARD_PAGE_TABS]; u8 items[3][SPRITE_SIZE]; };
    int page;
    int visible;
    int tab;
    int tab2;

    tab = 0;
    do {
        if (((Keyboard *)keyboard)->layout == KEYBOARD_LAYOUT_FULL) {
            visible = 1;
        } else {
            visible = 0;
        }
        SetControlVisibility((tab * SPRITE_SIZE) + (keyboard + KEYBOARD_PAGE_TABS), visible);
        tab += 1;
    } while (tab < 3);
    tab2 = 0;
    do {
        SetSpriteAnimationIndex((int)(((struct Tabs *)keyboard)->items[tab2]) + SPRITE_IMAGE,
                                (short) ((tab2 * 2) + KEYBOARD_ANIM_PAGE_TAB));
        tab2 += 1;
    } while (tab2 < 3);
    page = ((Keyboard *)keyboard)->page;
    SetSpriteAnimationIndex((page * SPRITE_SIZE) + (int) (keyboard + KEYBOARD_PAGE_TABS) + SPRITE_IMAGE,
                            (short) ((page * 2) + KEYBOARD_ANIM_PAGE_TAB + 1));
}
