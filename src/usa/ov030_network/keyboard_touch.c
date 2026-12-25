#include "wwdiy/dwc_util.h"

extern const DwcUtilPoint gKeyboardCharKeyPositions[], gKeyboardCharKeySize[];
extern const DwcUtilPoint gKeyboardSpecialKeyPositions[], gKeyboardSpecialKeySizes[];
extern const DwcUtilPoint gKeyboardButtonPositions[], gKeyboardButtonSize[];    /* cancel and OK */
extern const u16 gDwcUtilScreenRect[];
void keyboard_exchangeBack(int key);

enum { SPECIAL_CAPS, SPECIAL_SHIFT, SPECIAL_SPACE, SPECIAL_BACKSPACE, SPECIAL_KEYS };

/* While the stylus is down: draws the key under it pressed, as long as it is
 * the one the touch began on, and repeats a held backspace. */
void keyboard_touch(void)
{
    u16 rectangle[4];
    int i;

    if (DWCi_TPlCheck(gDwcUtilScreenRect)) {
        for (i = 0; i < DWC_UTIL_CHAR_KEYS; i++) {
            DWCi_Coord2Rect(&gKeyboardCharKeyPositions[i], gKeyboardCharKeySize, rectangle);
            if (DWCi_TPlCheck(rectangle)) {
                if (gDwcUtilKeyboard->touched != i)
                    goto released;
                keyboard_exchangeBack(i);
                goto done;
            }
        }
        for (i = SPECIAL_SPACE; i < SPECIAL_KEYS; i++) {
            DWCi_Coord2Rect(&gKeyboardSpecialKeyPositions[i], &gKeyboardSpecialKeySizes[i], rectangle);
            if (DWCi_TPlCheck(rectangle)) {
                if (gDwcUtilKeyboard->touched != i + DWC_UTIL_CHAR_KEYS)
                    goto released;
                keyboard_exchangeBack(i + DWC_UTIL_CHAR_KEYS);
                if (i != SPECIAL_BACKSPACE)
                    return;
                gDwcUtilKeyboard->repeatFrames++;
                if (gDwcUtilKeyboard->repeatFrames < DWC_UTIL_REPEAT_DELAY)
                    return;
                if (!gDwcUtilKeyboard->eraseEnabled) {
                    DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
                    gDwcUtilKeyboard->touched = -1;
                    return;
                }
                gDwcUtilKeyboard->code = DWC_UTIL_CODE_BACKSPACE;
                gDwcUtilKeyboard->repeatFrames -= DWC_UTIL_REPEAT_FRAMES;
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            DWCi_Coord2Rect(&gKeyboardButtonPositions[i], gKeyboardButtonSize, rectangle);
            if (DWCi_TPlCheck(rectangle)) {
                if (gDwcUtilKeyboard->touched != i + DWC_UTIL_KEYBOARD_BUTTONS)
                    goto released;
                keyboard_exchangeBack(i + DWC_UTIL_KEYBOARD_BUTTONS);
                goto done;
            }
        }
    }
released:
    keyboard_exchangeBack(-1);
done:
    gDwcUtilKeyboard->repeatFrames = 0;
}
