/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_WINlInitEx ov030_0223e494_usa_InitSetupWindow
#define gDwcUtilWindow target_022557bc
#define DWCi_GXlSetWndPlane target_02243698
#define DWCi_CEINlSetExCell target_022427d8
#define DWCi_CELLlSetPosition target_02242540
#define DWCi_CELLlSetPriority target_02242630
#define gDwcUtilWindowTextSizes target_0224ef68
#define DWCi_TSKlForm target_02244b80
#define gDwcUtilWindowTextOffset target_0224ef24
#define DWCi_MSGlGetEx target_0222e034
#define gDwcUtilMessageFile target_022556f8
#define DWCi_HEAPlAllocEx target_022438b4
#define G2x_SetBlendBrightness_ target_020913f0
#define gDwcUtilWindowFrameCells target_0224efd8
#define gDwcUtilWindowButtonCounts target_0224efe0
#define gDwcUtilWindowButtonCells target_0224ef4a
#define DWCi_FNTlFormEx target_02242dc0
#define DWCi_CELLlForm target_0224222c
#define DWCi_FNTlDrawRect target_022432e8
#define DWCi_CMNlFontFlag target_0222a058
#define DWCi_FNTlDisp target_022433bc
#define DWCi_GXlSetWndPosition target_02243580
#define gDwcUtilWindowTextArea target_0224ef2e
#define window_disp target_0223eb30
#define window_taskV target_0223e834
#define window_taskMove target_0223e894
/* NAMES END */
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
