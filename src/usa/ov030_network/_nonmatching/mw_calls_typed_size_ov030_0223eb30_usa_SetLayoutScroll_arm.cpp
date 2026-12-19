/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define window_disp ov030_0223eb30_usa_SetLayoutScroll
#define gDwcUtilWindow target_022557bc
#define gDwcUtilWindowPositions target_0224ef80
#define DWCi_CELLlSetPosition target_02242540
#define window_dispCell target_0223ecd8
#define gDwcUtilWindowSizes target_0224ef98
#define gDwcUtilWindowButtonCounts target_0224efe0
#define gDwcUtilWindowButtonPositions target_0224efb0
#define gDwcUtilWindowButtonPlaces target_0224ef36
#define DWCi_InputRect target_02243484
#define DWCi_GXlSetWndPosition target_02243580
/* NAMES END */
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
