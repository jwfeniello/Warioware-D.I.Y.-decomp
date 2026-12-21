#include "wwdiy/dwc_util.h"

void keyboard_changeColor(int key, int pressed);
void keyboard10_changeColor(int key, int pressed);

/* Draws another key of the keyboard as the pressed one; -1 for none. */
void keyboard_exchangeBack(s8 key) {
    if (key == gDwcUtilKeyboard->pressed) {
        return;
    }
    keyboard_changeColor(key, 1);
    keyboard_changeColor(gDwcUtilKeyboard->pressed, 0);
    gDwcUtilKeyboard->pressed = key;
}

/* ---- The number pad (keyboard10.c) ---- */

/* Draws another key of the number pad as the pressed one; -1 for none. */
void keyboard10_exchangeBack(s8 key) {
    if (key == gDwcUtilNumberPad->pressed) {
        return;
    }
    keyboard10_changeColor(key, 1);
    keyboard10_changeColor(gDwcUtilNumberPad->pressed, 0);
    gDwcUtilNumberPad->pressed = key;
}
