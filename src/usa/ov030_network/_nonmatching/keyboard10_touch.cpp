#include "wwdiy/dwc_util.h"

extern "C" {
extern DwcUtilPoint gNumberPadKeyPositions[], gNumberPadRowCounts, gNumberPadArrowPositions[], target_0224e8dc;
extern DwcUtilPoint gNumberPadButtonPositions[], gNumberPadButtonSize;
extern u16 gDwcUtilScreenRect[];
void keyboard10_exchangeBack(int key);

/* While the stylus is down: draws the key under it pressed, as long as it is
 * the one the touch began on, and repeats a held left arrow. */
void keyboard10_touch(void) {
    u32 rectangle[2];
    s32 i;

    if (!DWCi_TPlCheck(gDwcUtilScreenRect)) {
        goto released;
    }
    for (i = 0; i < DWC_UTIL_ARROW_KEYS; i++) {
        DWCi_Coord2Rect(gNumberPadKeyPositions + i, &gNumberPadRowCounts, rectangle);
        if (DWCi_TPlCheck(rectangle)) {
            if (gDwcUtilNumberPad->touched != i) {
                goto released;
            }
            keyboard10_exchangeBack(i);
            goto done;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCi_Coord2Rect(gNumberPadArrowPositions + i, &target_0224e8dc, rectangle);
        if (DWCi_TPlCheck(rectangle)) {
            if (gDwcUtilNumberPad->touched != i + DWC_UTIL_ARROW_KEYS) {
                goto released;
            }
            keyboard10_exchangeBack(i + DWC_UTIL_ARROW_KEYS);
            if (i != 0) {
                goto done;
            }
            gDwcUtilNumberPad->repeatFrames++;
            if (gDwcUtilNumberPad->repeatFrames < DWC_UTIL_REPEAT_DELAY) {
                return;
            }
            if (gDwcUtilNumberPad->eraseEnabled == 0) {
                DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
                *(u8 *)&gDwcUtilNumberPad->touched = 0xFF;        /* -1 */
                return;
            }
            gDwcUtilNumberPad->code = DWC_UTIL_CODE_LEFT_ARROW;
            gDwcUtilNumberPad->repeatFrames -= DWC_UTIL_REPEAT_FRAMES;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCi_Coord2Rect(gNumberPadButtonPositions + i, &gNumberPadButtonSize, rectangle);
        if (DWCi_TPlCheck(rectangle)) {
            if (gDwcUtilNumberPad->touched != i + DWC_UTIL_PAD_BUTTONS) {
                goto released;
            }
            keyboard10_exchangeBack(i + DWC_UTIL_PAD_BUTTONS);
            goto done;
        }
    }
released:
    keyboard10_exchangeBack(-1);
done:
    gDwcUtilNumberPad->repeatFrames = 0;
}

}
