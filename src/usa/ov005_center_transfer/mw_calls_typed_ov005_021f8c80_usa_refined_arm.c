/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UseKeyboardButtons ov005_021f8c80_usa_refined
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SetKeyboardOkAnimation target_021e3bb0
#define SetKeyboardCancelAnimation target_021e3bd0
/* NAMES END */
#include "wwdiy/center_exchange.h"
void SetSpriteAnimationIndex(void *, short);
void SetEntryAnimation(MenuSprite *, int, int);
void SetKeyboardOkAnimation(Keyboard *, short);               /* okAnimation */
void SetKeyboardCancelAnimation(Keyboard *, short);   /* cancelAnimation */
#define ANIM_CANCEL 0x37
#define ANIM_OK 0x3B
#define ANIM_BLANK 0xAA

/* The typing pages have two pairs of buttons in the same places: the footer's
 * Back and OK, which slide in with the page, and the keyboard's Cancel and
 * OK, which take the touches. Only one pair is drawn: the keyboard's when
 * `keyboardsOwn` is set (the page is in place), else the footer's. */
void UseKeyboardButtons(CenterScene *scene, int keyboardsOwn) {
    unsigned short cancel;
    unsigned short ok;
    MenuSprite *buttons;
    MenuSprite *buttonsAgain;

    if (keyboardsOwn != 0) {
        cancel = ANIM_CANCEL;
    } else {
        cancel = ANIM_BLANK;
    }
    SetKeyboardCancelAnimation(scene->keyboard, cancel);
    buttons = scene->footerButtons;
    if (keyboardsOwn != 0) {
        SetSpriteAnimationIndex(buttons[CENTER_BUTTON_BACK].image, ANIM_BLANK);
    } else {
        SetEntryAnimation(&buttons[CENTER_BUTTON_BACK], 0, 0);
    }
    if (keyboardsOwn != 0) {
        ok = ANIM_OK;
    } else {
        ok = ANIM_BLANK;
    }
    SetKeyboardOkAnimation(scene->keyboard, ok);
    buttonsAgain = scene->footerButtons;
    if (keyboardsOwn != 0) {
        SetSpriteAnimationIndex(buttonsAgain[CENTER_BUTTON_OK].image, ANIM_BLANK);
        return;
    }
    SetEntryAnimation(&buttonsAgain[CENTER_BUTTON_OK], 0, 0);
}
