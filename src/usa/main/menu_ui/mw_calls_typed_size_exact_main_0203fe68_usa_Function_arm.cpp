/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateShelfPageTabs main_0203fe68_usa_Function
#define gSaveManager target_021a2d24
#define SetEntryAnimation target_02011960
#define SetSpriteAnimationIndex target_0200aa2c
#define IsItemRowObtained target_02029620
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef int s32;

/* SaveRecord.menuEntryState (wwdiy/save.h), as an offset into gSaveManager. */
#define SAVE_MENU_ENTRY_STATE_OFFSET 0x2a82

extern "C" {
extern u8 gSaveManager[];
/* Shows the animation of the sprite's layout record for `state`. */
void SetEntryAnimation(MenuSprite *sprite, s32 state, s32 b);
void SetSpriteAnimationIndex(u8 *image, s32 animation);
/* Nonzero when every item of row `row` of kind `kind` is obtained. */
s32 IsItemRowObtained(u8 *manager, s32 kind, s32 row);
}

/* Draws the five page tabs in the state for `source` (source 2 as 0). On
 * the game shelf of built-in items (kind 0, SHELF_SOURCE_ITEMS) a tab whose
 * menu entry is still locked shows SHELF_ANIM_LOCKED_TAB, and one whose row
 * is not fully obtained shows state 2. */
extern "C" void UpdateShelfPageTabs(Shelf *shelf)
{
    s32 state = shelf->source;
    if (state == 2) {
        state = 0;
    }
    for (s32 i = 0; i < SHELF_PAGE_TABS; i++) {
        MenuSprite *tab = &shelf->buttons[i];
        SetEntryAnimation(tab, state, 0);
        if (shelf->kind == 0 && state == SHELF_SOURCE_ITEMS) {
            SetEntryAnimation(tab, shelf->source, 0);
            if (gSaveManager[SAVE_MENU_ENTRY_STATE_OFFSET + i] == 0) {
                SetSpriteAnimationIndex(tab->image, SHELF_ANIM_LOCKED_TAB);
            } else if (IsItemRowObtained(gSaveManager, 0, i) == 0) {
                SetEntryAnimation(tab, 2, 0);
            }
        }
    }
}
