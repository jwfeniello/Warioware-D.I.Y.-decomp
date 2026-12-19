/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetusbready1_procNotFound ov030_0223b700_usa_call
#define scenesetusbready1_procNotFound1 ov030_0223b72c_usa_call
#define DWCi_SCREENlInit ov030_0223b810_usa_call
#define DWCi_SCREENlRenew ov030_0223b89c_usa
#define DWCi_SCREENlCopy ov030_0223b8b4_usa_call
#define screen_taskLoad ov030_0223b90c_usa_call
#define DWCi_SBlGet ov030_0223bb38_usa
#define DWCi_SBlGetState ov030_0223bb4c_usa
#define DWCi_SBlEnable ov030_0223bb6c_usa
#define DWCi_SBlDisable ov030_0223bb84_usa
#define scrollbar_setPos ov030_0223c0ac_usa_call
#define DWCi_SEARCHlInit ov030_0223c0e8_usa_call
#define DWCi_SETTINGlGet ov030_0223c5d8_usa
#define DWCi_SETTINGlSetIpAuto ov030_0223c5ec_usa
#define DWCi_SETTINGlSetDnsAuto ov030_0223c600_usa
#define DWCi_SETTINGlSetSsid ov030_0223c614_usa_call
#define DWCi_SETTINGlGetIp ov030_0223c898_usa_call
#define DWCi_SETTINGlGetNetMask ov030_0223c8d8_usa_call
#define DWCi_SETTINGlGetSetType ov030_0223c9e4_usa
#define DWCi_SETTINGlGetMemMap ov030_0223cddc_usa
#define DWCi_SETTINGlErasePage ov030_0223cdec_usa_call
#define step_taskChangeScr ov030_0223dd64_usa_call
#define DWCi_USBAPlSetCallback ov030_0223e04c_usa_body
#define DWCi_WINlEnd ov030_0223e7c0_usa_call
#define gDwcUtilSettings target_022557a8
#define gDwcUtilScreen target_02255794
#define gDwcUtilScrollBar target_022557a0
#define str_3d_3d_3d_3d target_02251738
#define DC_FlushRange target_02093e28
#define OS_SPrintf target_02092cbc
#define gDwcUtilStepScreen target_022557b0
#define window_taskEnd target_0223ee24
#define MIi_CpuCopyFast target_020955c4
#define MIi_CpuCopy16 target_020954f0
#define MI_CpuCopy8 target_020956d8
#define MI_CpuFill8 target_0209561c
#define GXS_LoadBG1Scr target_02091ba4
#define setting_write target_0223ced8
#define scenesetusbready1_endScene target_0223b494
#define DWCi_ChangeScene target_0222de28
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_TSKlForm target_02244b80
#define gDwcUtilApScan target_022557a4
#define DWCi_TSKlDelete target_02244c28
#define gDwcUtilWindow target_022557bc
#define DWCi_WINlGet target_0223e804
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_WINlIsInit target_0223e818
#define GX_LoadBG2Scr target_02091c04
#define DWCi_CELLlSetPosition target_02242540
#define DWCi_ARClRelease target_02242078
#define gDwcUtilUsbAp target_022557b8
/* NAMES END */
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
