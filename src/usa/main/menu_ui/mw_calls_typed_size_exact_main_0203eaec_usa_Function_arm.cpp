/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateShelfStrip main_0203eaec_usa_Function
#define PressShelfPageTab target_0203e504
#define gKeyInput target_020c975c
#define ShowNextShelfPage target_0203e838
#define ShowPreviousShelfPage target_0203e670
#define SetBgScrollFromWidgetC4 target_0200fba4
#define CopyTilemapRowAtPosition target_0203fd00
#define UpdateKeyboardPageArrows target_0203fe00
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

/* The sprite class's virtual methods up to slot 11, which tells whether
 * the touch is over the sprite, probably. */
struct SpriteMethods {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual s32 IsTouched();
};

/* gKeyInput, valid while byte 0x78 is set. The page handlers test word
 * 0 (probably the held buttons); this step turns pages on word 8, probably
 * the buttons with key repeat. */
struct KeyInput {
    u8 pad0[8];
    u32 repeated;
    u8 pad1[0x78 - 0xc];
    u8 valid;
};

/* Byte 0x21 of the shelf's list: while bit 2 is set the page keys are
 * ignored (meaning otherwise unknown). */
struct ShelfListBits21 {
    u8 bits0 : 2;
    u8 keysLocked : 1;
    u8 bits3 : 5;
};

extern "C" {
extern KeyInput gKeyInput;
/* The strip's BG scroll from the widget at 0xC4 (SCENE_STEP_BG_SCROLL_C4). */
void SetBgScrollFromWidgetC4(Shelf *shelf);
void ShowNextShelfPage(Shelf *shelf, MenuSprite *arrow);
void ShowPreviousShelfPage(Shelf *shelf, MenuSprite *arrow);
void PressShelfPageTab(Shelf *shelf, MenuSprite *tab);
void CopyTilemapRowAtPosition(Shelf *shelf);
void UpdateKeyboardPageArrows(Shelf *shelf);
}

#define IS_TOUCHED(sprite) (((SpriteMethods *)(sprite))->IsTouched())

/* The strip's step (SHELF_HANDLER_STRIP_STEP), every frame: Right or A
 * turns to the next page, Left or Y to the previous one. While a dragged
 * item hovers on a page button (hoverTimer counting), after
 * SHELF_HOVER_FRAMES frames the button under the touch is pressed (next,
 * previous, then tabs 0-4); the timer then stops if none is. Then the
 * background and the arrows are updated. */
extern "C" void UpdateShelfStrip(Shelf *shelf)
{
    SetBgScrollFromWidgetC4(shelf);
    if (!((ShelfListBits21 *)&shelf->list.flags21)->keysLocked) {
        u32 keys = gKeyInput.valid != 0 ? gKeyInput.repeated : 0;
        s32 direction = 0;
        if (keys & SHELF_KEYS_NEXT) {
            direction++;
        }
        if (keys & SHELF_KEYS_PREVIOUS) {
            direction--;
        }
        if (direction == 1) {
            ShowNextShelfPage(shelf, &shelf->buttons[SHELF_BUTTON_NEXT]);
        } else if (direction == -1) {
            ShowPreviousShelfPage(shelf, &shelf->buttons[SHELF_BUTTON_PREVIOUS]);
        }
    }
    if (shelf->hoverTimer != 0) {
        if (++shelf->hoverTimer == SHELF_HOVER_FRAMES) {
            if (IS_TOUCHED(&shelf->buttons[SHELF_BUTTON_NEXT])) {
                ShowNextShelfPage(shelf, &shelf->buttons[SHELF_BUTTON_NEXT]);
            } else if (IS_TOUCHED(&shelf->buttons[SHELF_BUTTON_PREVIOUS])) {
                ShowPreviousShelfPage(shelf, &shelf->buttons[SHELF_BUTTON_PREVIOUS]);
            } else if (IS_TOUCHED(&shelf->buttons[0])) {
                PressShelfPageTab(shelf, &shelf->buttons[0]);
            } else if (IS_TOUCHED(&shelf->buttons[1])) {
                PressShelfPageTab(shelf, &shelf->buttons[1]);
            } else if (IS_TOUCHED(&shelf->buttons[2])) {
                PressShelfPageTab(shelf, &shelf->buttons[2]);
            } else if (IS_TOUCHED(&shelf->buttons[3])) {
                PressShelfPageTab(shelf, &shelf->buttons[3]);
            } else if (IS_TOUCHED(&shelf->buttons[4])) {
                PressShelfPageTab(shelf, &shelf->buttons[4]);
            } else {
                shelf->hoverTimer = -1;
            }
            shelf->hoverTimer++;
        }
    }
    CopyTilemapRowAtPosition(shelf);
    UpdateKeyboardPageArrows(shelf);
}
