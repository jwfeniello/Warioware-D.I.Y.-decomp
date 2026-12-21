#include "wwdiy/dwc_move.h"

/* Draws the dialog box while it moves in or out: everything above line `y`
 * is hidden. */
extern "C" void window_disp(int y)
{
    DWCi_CELLlSetPosition(gDwcUtilWindow->frame, -1, gDwcUtilWindowPositions[gDwcUtilWindow->layout].x, y);
    DWCi_CELLlSetPosition(gDwcUtilWindow->textCell, -1, gDwcUtilWindowPositions[gDwcUtilWindow->layout].x + 8, y + 8);
    window_dispCell(gDwcUtilWindow->frame, y);
    window_dispCell(gDwcUtilWindow->textCell, y);
    for (int i = 0; i < gDwcUtilWindowButtonCounts[gDwcUtilWindow->layout]; i++) {
        int layout = gDwcUtilWindow->layout;
        const UtilPoint *pos = &gDwcUtilWindowButtonPositions[0][layout * 2 + gDwcUtilWindowButtonPlaces[0][layout * 2 + i]];
        DWCi_CELLlSetPosition(gDwcUtilWindow->buttons[i], -1, pos->x, y + pos->y - gDwcUtilWindowPositions[layout].y);
        window_dispCell(gDwcUtilWindow->buttons[i], y);
    }
    int layout = gDwcUtilWindow->layout;
    int top = y & 0xff;
    int bottom;
    if (top >= 192) {
        bottom = 0;
        top = 0;
    } else {
        bottom = top + gDwcUtilWindowSizes[layout].height;
    }
    if (bottom > 192)
        bottom = 192;
    UtilRect rect;
    DWCi_InputRect(gDwcUtilWindowPositions[layout].x, top,
                   gDwcUtilWindowPositions[layout].x + gDwcUtilWindowSizes[layout].width, bottom, &rect);
    DWCi_GXlSetWndPosition(0, 0, &rect);
}
