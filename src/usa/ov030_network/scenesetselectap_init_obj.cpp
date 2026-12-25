#include "wwdiy/dwc_util.h"

extern "C" {
extern const u8 InitProfileSprites_data_0224ecac[];          /* cells of the buttons, for each kind of setup */
extern const DwcUtilPoint gSelectApButtonPositions[];        /* three buttons, three erase buttons */
#define PAGE target_0225576c.page                      /* gDwcUtilSelectApPage */

/* Makes a button for each of the three connections, showing how it was set
 * up, and an erase button for those in use. */
void scenesetselectap_initObj(void) {
    int type;
    int i;

    for (i = 0; i < 3; i++) {
        type = DWCi_SETTINGlGetSetType(i);
        if (type == DWC_UTIL_SET_TYPE_UNUSED) {
            type = 3;
        } else {
            PAGE->eraseButtons[i] = DWCi_CEINlSetExCell(DWC_UTIL_MAIN, 17, 1);
            int position = i + 3;
            DWCi_CELLlSetPosition(PAGE->eraseButtons[i], -1, gSelectApButtonPositions[position].x,
                                  gSelectApButtonPositions[position].y);
            DWCi_CELLlSetPriority(PAGE->eraseButtons[i], -1, 3);
        }
        PAGE->buttons[i] = DWCi_CEINlSetExCell(DWC_UTIL_MAIN, InitProfileSprites_data_0224ecac[type], 1);
        DWCi_CELLlSetPosition(PAGE->buttons[i], -1, gSelectApButtonPositions[i].x, gSelectApButtonPositions[i].y);
        DWCi_CELLlSetPriority(PAGE->buttons[i], -1, 3);
    }
}

}
