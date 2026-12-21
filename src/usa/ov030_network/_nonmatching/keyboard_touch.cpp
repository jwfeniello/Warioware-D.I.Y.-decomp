#include "wwdiy/dwc_util.h"

extern "C" {
extern DwcUtilPoint gKeyboardCharKeyPositions[], gKeyboardCharKeySize;
extern DwcUtilPoint gKeyboardEditKeyPositions[], gKeyboardEditKeySizes[];      /* space and backspace */
extern DwcUtilPoint gKeyboardButtonPositions[], gKeyboardButtonSize;           /* cancel and OK */
extern u16 gDwcUtilScreenRect[];
void keyboard_exchangeBack(int key);

/* While the stylus is down: draws the key under it pressed, as long as it is
 * the one the touch began on, and repeats a held backspace. */
void keyboard_touch(void) {
    u32 rectangle[2];
    s32 i;

    if (!DWCi_TPlCheck(gDwcUtilScreenRect)) {
        goto released;
    }
    for (i = 0; i < DWC_UTIL_CHAR_KEYS; i++) {
        DWCi_Coord2Rect(&gKeyboardCharKeyPositions[i], &gKeyboardCharKeySize, rectangle);
        if (DWCi_TPlCheck(rectangle)) {
            if (gDwcUtilKeyboard->touched != i) {
                goto released;
            }
            keyboard_exchangeBack(i);
            goto done;
        }
    }
    for (i = 2; i < 4; i++) {
        DWCi_Coord2Rect(&gKeyboardEditKeyPositions[i - 2], &gKeyboardEditKeySizes[i - 2], rectangle);
        if (DWCi_TPlCheck(rectangle)) {
            if (gDwcUtilKeyboard->touched != i + DWC_UTIL_CHAR_KEYS) {
                goto released;
            }
            keyboard_exchangeBack(i + DWC_UTIL_CHAR_KEYS);
            if (i != 3) {
                return;
            }
            gDwcUtilKeyboard->repeatFrames++;
            if (gDwcUtilKeyboard->repeatFrames < DWC_UTIL_REPEAT_DELAY) {
                return;
            }
            if (gDwcUtilKeyboard->eraseEnabled == 0) {
                DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
                *(u8 *)&gDwcUtilKeyboard->touched = 0xFF;         /* -1 */
                return;
            }
            gDwcUtilKeyboard->code = DWC_UTIL_CODE_BACKSPACE;
            gDwcUtilKeyboard->repeatFrames -= DWC_UTIL_REPEAT_FRAMES;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCi_Coord2Rect(&gKeyboardButtonPositions[i], &gKeyboardButtonSize, rectangle);
        if (DWCi_TPlCheck(rectangle)) {
            if (gDwcUtilKeyboard->touched != i + DWC_UTIL_KEYBOARD_BUTTONS) {
                goto released;
            }
            keyboard_exchangeBack(i + DWC_UTIL_KEYBOARD_BUTTONS);
            goto done;
        }
    }
released:
    keyboard_exchangeBack(-1);
done:
    gDwcUtilKeyboard->repeatFrames = 0;
}

}
