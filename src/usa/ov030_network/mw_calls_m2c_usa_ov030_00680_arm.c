/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard_exchangeBack ov030_0222b3a8_usa_m2c
#define keyboard10_exchangeBack ov030_0222ce50_usa_m2c
#define keyboard_changeColor target_0222b92c
#define keyboard10_changeColor target_0222d298
#define gDwcUtilKeyboard target_022556bc
#define gDwcUtilNumberPad target_022556c0
/* NAMES END */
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
