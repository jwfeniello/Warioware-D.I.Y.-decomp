#include "wwdiy/dwc_util.h"

extern const char str_3d_3d_3d_3d[];                   /* the format of an address */
void target_0223b90c(void);                            /* task, below */
void window_taskEnd(void);
void MIi_CpuCopyFast(const void *source, void *target, int size);
void MIi_CpuCopy16(const void *source, void *target, int size);
void MI_CpuCopy8(const void *source, void *target, int size);
void MI_CpuFill8(void *data, int value, int size);
void DC_FlushRange(const void *data, int size);
void GXS_LoadBG1Scr(const void *data, int offset, int size);
int OS_SPrintf(char *target, const char *format, ...);
int setting_write(int connection);

void scenesetusbready1_endScene(void);
void target_0223b72c(void); /* scenesetusbready1_procNotFound1, below */

/* ---- Looking for the USB Connector (scenesetusbready1.c) ---- */

/* "Unable to find the USB Connector": closes the message window. */
void scenesetusbready1_procNotFound(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        target_0223e7c0(); /* DWCi_WINlEnd */
        DWCi_ChangeScene(target_0223b72c); /* scenesetusbready1_procNotFound1 */
    }
}

/* Once the message window is gone, leaves the page. */
void scenesetusbready1_procNotFound1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetusbready1_endScene);
    }
}

/* ---- The copy of a background (screen.c) ---- */

/* Starts a copy of the background that the list writes its rows to. */
void DWCi_SCREENlInit(const void *tiles) {
    DwcUtilScreenBuffer *buffer = DWCi_HEAPlAllocEx(sizeof(DwcUtilScreenBuffer), 4);

    gDwcUtilScreen.buffer = buffer;
    MIi_CpuCopyFast(tiles, buffer->tiles, DWC_UTIL_SCREEN_SIZE);
    gDwcUtilScreen.buffer->task = DWCi_TSKlForm(DWC_UTIL_TASKS_VBLANK, target_0223b90c, NULL, DWC_UTIL_TASK_PRIORITY); /* screen_taskLoad */
}

/* Has the copy loaded at the next vertical blank. */
void DWCi_SCREENlRenew(void) {
    gDwcUtilScreen.buffer->changed = 1;
}

/* Copies `rows` rows of `width` tiles out of a background 32 tiles wide. */
void DWCi_SCREENlCopy(const u16 *source, int offset, int width, int rows) {
    u16 *target = gDwcUtilScreen.buffer->tiles + offset;
    int i;

    for (i = 0; i < rows; i++) {
        MIi_CpuCopy16(source, target, width * 2);
        source += 32;
        target += 32;
    }
}

/* Task of the vertical blank: loads the copy when it has changed. */
void screen_taskLoad(void) {
    if (gDwcUtilScreen.buffer->changed != 0) {
        DC_FlushRange(gDwcUtilScreen.buffer->tiles, DWC_UTIL_SCREEN_SIZE);
        GX_LoadBG2Scr(gDwcUtilScreen.buffer->tiles, 0, DWC_UTIL_SCREEN_SIZE);
        gDwcUtilScreen.buffer->changed = 0;
    }
}

/* ---- The scroll bar (scrollbar.c) ---- */

/* The position of the handle. */
u32 DWCi_SBlGet(void) {
    return gDwcUtilScrollBar->position;
}

/* What the stylus does to the scroll bar. */
u32 DWCi_SBlGetState(void) {
    return gDwcUtilScrollBar->state;
}

/* Lets the stylus move the scroll bar, or not. */
void DWCi_SBlEnable(void) {
    gDwcUtilScrollBar->disabled = 0;
}

void DWCi_SBlDisable(void) {
    gDwcUtilScrollBar->disabled = 1;
}

/* Moves the handle. */
void scrollbar_setPos(int position) {
    DWCi_CELLlSetPosition(gDwcUtilScrollBar->handle, -1, gDwcUtilScrollBar->x, position + gDwcUtilScrollBar->y);
    gDwcUtilScrollBar->position = position;
}

/* ---- Searching access points (search.c) ---- */

/* Gets the memory for a search of access points. */
void DWCi_SEARCHlInit(void) {
    if (gDwcUtilApScan == NULL) {
        gDwcUtilApScan = DWCi_HEAPlAllocEx(0x1E60, 32);
    }
}

/* ---- The settings (setting.c) ---- */

/* The settings being edited. */
DwcUtilSettingsEdit *DWCi_SETTINGlGet(void) {
    return &gDwcUtilSettings->edit;
}

/* Whether the address and the DNS servers are obtained automatically. */
void DWCi_SETTINGlSetIpAuto(u32 automatic) {
    gDwcUtilSettings->edit.autoIp = automatic;
}

void DWCi_SETTINGlSetDnsAuto(u32 automatic) {
    gDwcUtilSettings->edit.autoDns = automatic;
}

/* Sets the SSID, which makes this a setup by hand. */
void DWCi_SETTINGlSetSsid(const u8 *ssid) {
    MI_CpuCopy8(ssid, gDwcUtilSettings->edit.ssid, sizeof(gDwcUtilSettings->edit.ssid));
    gDwcUtilSettings->edit.setType = 0;
}

/* Writes the IP address as text. */
void DWCi_SETTINGlGetIp(char *text) {
    OS_SPrintf(text, str_3d_3d_3d_3d, gDwcUtilSettings->edit.ip[0], gDwcUtilSettings->edit.ip[1],
               gDwcUtilSettings->edit.ip[2], gDwcUtilSettings->edit.ip[3]);
}

/* Writes the net mask as text. */
void DWCi_SETTINGlGetNetMask(char *text) {
    OS_SPrintf(text, str_3d_3d_3d_3d, gDwcUtilSettings->edit.netMask[0], gDwcUtilSettings->edit.netMask[1],
               gDwcUtilSettings->edit.netMask[2], gDwcUtilSettings->edit.netMask[3]);
}

/* How a connection was set up (DWC_UTIL_SET_TYPE_...). */
u32 DWCi_SETTINGlGetSetType(u32 connection) {
    return gDwcUtilSettings->pages[connection].setType;
}

/* All the saved settings. */
DwcUtilSettings *DWCi_SETTINGlGetMemMap(void) {
    return gDwcUtilSettings;
}

/* Erases the settings of a connection, all but the Wi-Fi ID, and saves. */
int DWCi_SETTINGlErasePage(int connection) {
    DwcUtilSettingsPage *page = &gDwcUtilSettings->pages[connection];

    MI_CpuFill8(page, 0, 239);
    page->setType = DWC_UTIL_SET_TYPE_UNUSED;
    return setting_write(connection);
}

/* ---- The step marks (step.c) ---- */

/* Task of the vertical blank: loads another background for the step marks. */
void step_taskChangeScr(DwcUtilTask *task) {
    DC_FlushRange(gDwcUtilStepScreen, DWC_UTIL_SCREEN_SIZE);
    GXS_LoadBG1Scr(gDwcUtilStepScreen, 0, DWC_UTIL_SCREEN_SIZE);
    DWCi_ARClRelease(gDwcUtilStepScreen);
    DWCi_TSKlDelete(DWC_UTIL_TASKS_VBLANK, task);
}

/* ---- The USB Connector (usbap.c) ---- */

/* Who hears what the search for a USB Connector finds. */
void DWCi_USBAPlSetCallback(void (*callback)()) {
    gDwcUtilUsbAp->callback = callback;
}

/* ---- The message window (window.c) ---- */

/* Closes the message window. */
void DWCi_WINlEnd(void) {
    DWCi_TSKlDelete(DWC_UTIL_TASKS_FRAME, gDwcUtilWindow->task);
    gDwcUtilWindow->task = DWCi_TSKlForm(DWC_UTIL_TASKS_VBLANK, window_taskEnd, NULL, DWC_UTIL_TASK_PRIORITY);
}
