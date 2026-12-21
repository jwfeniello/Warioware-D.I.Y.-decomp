#include "wwdiy/dwc_util.h"

extern u8 keyboard10_dispFocus_data_0224e94e[], keyboard10_dispFocus_data_0224e950[];

/* Puts the cursor on the key in focus. */
void keyboard10_dispFocus(void) {
    s32 offset;
    s32 cell;

    if (gDwcUtilNumberPad->focus <= DWC_UTIL_PAD_BUTTONS - 1) {
        cell = 68;
    } else {
        cell = 69;
    }
    DWCi_CEINlSet(DWC_UTIL_MAIN, cell, DWCi_CELLlGetObj(gDwcUtilNumberPad->cursor, 0));
    DWCi_CELLlSetPriority(gDwcUtilNumberPad->cursor, -1, 2);
    offset = gDwcUtilNumberPad->focus * 4;
    DWCi_CELLlSetPosition(gDwcUtilNumberPad->cursor, -1, *(u16 *)(keyboard10_dispFocus_data_0224e94e + offset),
                          *(u16 *)(keyboard10_dispFocus_data_0224e950 + offset));
}
