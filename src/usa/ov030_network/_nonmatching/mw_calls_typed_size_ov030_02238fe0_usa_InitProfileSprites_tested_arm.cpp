/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetselectap_initObj ov030_02238fe0_usa_InitProfileSprites
#define gSelectApButtonPositions target_0224ecce
#define InitProfileSprites_data_0224ecac target_0224ecac
#define DWCi_CEINlSetExCell target_022427d8
#define DWCi_CELLlSetPosition target_02242540
#define DWCi_CELLlSetPriority target_02242630
#define DWCi_SETTINGlGetSetType target_0223c9e4
/* NAMES END */
/* As an array here: with the struct of the header the compiler reads the
 * pointers back after each store. */
#define target_0225576c gSelectApPageStruct
#include "wwdiy/dwc_util.h"
#undef target_0225576c

extern "C" {
extern u8 InitProfileSprites_data_0224ecac[];          /* cells of the buttons, for each kind of setup */
extern DwcUtilPoint gSelectApButtonPositions[];        /* three buttons, three erase buttons */
extern DwcUtilSelectAp *target_0225576c[];
#define PAGE (target_0225576c[1])                      /* the member "page" of it */

/* Makes a button for each of the three connections, showing how it was set
 * up, and an erase button for those in use. */
void scenesetselectap_initObj(void) {
    for (int i = 0; i < 3; i++) {
        int type = DWCi_SETTINGlGetSetType(i);
        if (type == DWC_UTIL_SET_TYPE_UNUSED)
            type = 3;
        else {
            {
                DwcUtilCells *cells = DWCi_CEINlSetExCell(DWC_UTIL_MAIN, 17, 1);
                PAGE->eraseButtons[i] = cells;
            }
            DWCi_CELLlSetPosition(PAGE->eraseButtons[i], -1, gSelectApButtonPositions[i + 3].x,
                                  gSelectApButtonPositions[i + 3].y);
            DWCi_CELLlSetPriority(PAGE->eraseButtons[i], -1, 3);
        }
        {
            DwcUtilCells *cells = DWCi_CEINlSetExCell(DWC_UTIL_MAIN, InitProfileSprites_data_0224ecac[type], 1);
            PAGE->buttons[i] = cells;
        }
        DWCi_CELLlSetPosition(PAGE->buttons[i], -1, gSelectApButtonPositions[i].x,
                              gSelectApButtonPositions[i].y);
        DWCi_CELLlSetPriority(PAGE->buttons[i], -1, 3);
    }
}

}
