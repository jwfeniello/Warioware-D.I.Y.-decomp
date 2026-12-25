#include "wwdiy/dwc_move.h"

/* Draws the dialog box while it moves in or out: everything above line `y`
 * is hidden. */
extern "C" void window_disp(int y)
{
    UtilRect rect;
    int i;

    DWCi_CELLlSetPosition(gDwcUtilWindow->frame, -1, gDwcUtilWindowPositions[gDwcUtilWindow->layout].x, y);
    DWCi_CELLlSetPosition(gDwcUtilWindow->textCell, -1, gDwcUtilWindowPositions[gDwcUtilWindow->layout].x + 8, y + 8);
    window_dispCell(gDwcUtilWindow->frame, y);
    window_dispCell(gDwcUtilWindow->textCell, y);
    for (i = 0; i < gDwcUtilWindowButtonCounts[gDwcUtilWindow->layout]; i++) {
        int place = gDwcUtilWindowButtonPlaces[gDwcUtilWindow->layout][i];

        DWCi_CELLlSetPosition(gDwcUtilWindow->buttons[i], -1,
                              gDwcUtilWindowButtonPositions[gDwcUtilWindow->layout][place].x,
                              y + gDwcUtilWindowButtonPositions[gDwcUtilWindow->layout][place].y -
                                  gDwcUtilWindowPositions[gDwcUtilWindow->layout].y);
        window_dispCell(gDwcUtilWindow->buttons[i], y);
    }

    int top = y & 0xff;
    int bottom;
    if (top >= 192) {
        bottom = 0;
        top = 0;
    } else {
        bottom = top + gDwcUtilWindowSizes[gDwcUtilWindow->layout].height;
    }
    if (bottom > 192)
        bottom = 192;
    DWCi_InputRect(gDwcUtilWindowPositions[gDwcUtilWindow->layout].x, top,
                   gDwcUtilWindowPositions[gDwcUtilWindow->layout].x + gDwcUtilWindowSizes[gDwcUtilWindow->layout].width,
                   bottom, &rect);
    DWCi_GXlSetWndPosition(0, 0, &rect);
}
