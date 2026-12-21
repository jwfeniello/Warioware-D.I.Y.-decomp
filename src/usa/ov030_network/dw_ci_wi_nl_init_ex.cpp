#include "wwdiy/dwc_move.h"

/* Opens the dialog box with message `message`: frame, buttons and text as
 * sprites and a window, waiting below the screen. With `darken` the screen
 * behind is darkened before the box moves in. */
extern "C" void DWCi_WINlInitEx(int message, int layout, u8 darken, int slot, int value)
{
    WindowPlanes planes = *(const WindowPlanes *)(gDwcUtilWindowTextOffset + 4);
    void *text = DWCi_MSGlGetEx(gDwcUtilMessageFile, message, slot, value);
    gDwcUtilWindow = (DialogWork *)DWCi_HEAPlAllocEx(sizeof(DialogWork), 4);
    gDwcUtilWindow->layout = layout;
    gDwcUtilWindow->result = DIALOG_HIDDEN;
    gDwcUtilWindow->darken = darken;
    G2x_SetBlendBrightness_(REG_BLEND_MAIN, 31, 0);
    gDwcUtilWindow->frame = DWCi_CEINlSetExCell(0, gDwcUtilWindowFrameCells[layout], 0);
    DWCi_CELLlSetPosition(gDwcUtilWindow->frame, -1, 256, 0);
    DWCi_CELLlSetPriority(gDwcUtilWindow->frame, -1, 0);
    for (int i = 0; i < gDwcUtilWindowButtonCounts[layout]; i++) {
        gDwcUtilWindow->buttons[i] =
            DWCi_CEINlSetExCell(0, gDwcUtilWindowButtonCells[layout][i], 0);
        DWCi_CELLlSetPosition(gDwcUtilWindow->buttons[i], -1, 256, 0);
        DWCi_CELLlSetPriority(gDwcUtilWindow->buttons[i], -1, 0);
    }
    int cellCount;
    gDwcUtilWindow->text = DWCi_FNTlFormEx(0, 32, 12, 1, &cellCount, 0);
    gDwcUtilWindow->textCell = DWCi_CELLlForm(0, cellCount, 0);
    DWCi_FNTlDrawRect(gDwcUtilWindow->text, 0, 0, gDwcUtilWindowTextSizes[layout].width,
                      gDwcUtilWindowTextSizes[layout].height, 2, DWCi_CMNlFontFlag(), text);
    DWCi_FNTlDisp(gDwcUtilWindow->text, 256, 0, gDwcUtilWindow->textCell, 0);
    DWCi_GXlSetWndPlane(0, 0, 31, 0);
    DWCi_GXlSetWndPlane(0, 1, 31, planes.effect[gDwcUtilWindow->layout]);
    DWCi_GXlSetWndPlane(0, 3, 31, 1);
    DWCi_GXlSetWndPosition(0, 1, &gDwcUtilWindowTextArea);
    window_disp(192);
    REG_DISPCNT = (REG_DISPCNT & ~0xE000) | 0x6000; /* both windows on */
    if (darken)
        gDwcUtilWindow->task = DWCi_TSKlForm(TASKS_VBLANK, window_taskV, 0, 120);
    else
        gDwcUtilWindow->task = DWCi_TSKlForm(TASKS_VBLANK, window_taskMove, 0, 120);
}
