#include "wwdiy/dwc_util.h"

#define PALETTE_RAM ((u8 *)0x05000000)
#define PALETTE_SIZE 0x20
void MIi_CpuCopy16(const void *source, void *target, int size);
void scrollbar_setPos(int position);
void scenesetusbready1_cbUsb();
void target_0223b99c(DwcUtilTask *task); /* task, below */
void target_0223b9f4(DwcUtilTask *task); /* task, below */

extern const char str_char_jbBgStep3_ncg_l_022516f4[];
extern const char str_char_ybBgStep3_ncl_l_0225170c[];
extern const char str_char_jb4Usb_nsc_l[];

void scenesetusbready_endScene2(void);
void scenesetusbready1_procInit2(void);
void scenesetusbready1_procScene(void);
void scenesetusbready1_endScene(void);
void target_0223b520(void); /* scenesetusbready1_endScene2, below */

/* ---- "Insert the Nintendo Wi-Fi USB Connector" (scenesetusbready.c) ---- */

/* Fades the page out; the upper screen stays when going on. */
void scenesetusbready_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    DWCi_BTNlEnd();
    if (gDwcUtilUsbReadyConfirmed == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetusbready_endScene2);
}

/* ---- Looking for the USB Connector (scenesetusbready1.c) ---- */

/* Is the lid closed? */
s32 scenesetusbready1_isFold(void) {
    if (DWC_UTIL_LID_CLOSED) {
        return 1;
    }
    return 0;
}

/* Loads the background of the page. */
void scenesetusbready1_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jbBgStep3_ncg_l_022516f4, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_ybBgStep3_ncl_l_0225170c, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_jb4Usb_nsc_l, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void scenesetusbready1_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(2);
    DWCi_ChangeScene(scenesetusbready1_procInit2);
}

/* At the press of "cancel", stops looking. */
void scenesetusbready1_button(void) {
    if (gDwcUtilUsbState != DWC_UTIL_USB_LOOKING) {
        return;
    }
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_CANCEL) {
        return;
    }
    gDwcUtilUsbState = DWC_UTIL_USB_CANCELLED;
    DWCi_SNDlStop();
    DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
    DWCi_ChangeScene(scenesetusbready1_endScene);
}

/* Fades the page out, with the upper screen when going back. */
void scenesetusbready1_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    DWCi_BTNlEnd();
    if ((u8)(gDwcUtilUsbState + 0xFE) <= 1) {     /* cancelled or not found */
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0223b520); /* scenesetusbready1_endScene2 */
}

/* Once it is faded out, shows the success, or goes back to the connections
 * (cancelled) or to the first page (not found). */
void scenesetusbready1_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if ((gDwcUtilUsbState == DWC_UTIL_USB_CANCELLED) && DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_USBAPlEnd();
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if ((u8)(gDwcUtilUsbState + 0xFE) <= 1) {     /* cancelled or not found */
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilUsbState == DWC_UTIL_USB_CANCELLED) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectAp);
        return;
    }
    if (gDwcUtilUsbState == DWC_UTIL_USB_NOT_FOUND) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetUsbReady);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(DWCi_SceneSetUsbComplete);
}

/* "Search for a different one?": once the message window is gone, keeps the
 * one found or goes on looking. */
void scenesetusbready1_procBoth1(void) {
    if (DWCi_WINlIsInit()) {
        return;
    }
    if (gDwcUtilUsbState == DWC_UTIL_USB_FOUND) {
        DWCi_ChangeScene(scenesetusbready1_endScene);
        return;
    }
    DWCi_SNDlPlay(DWC_UTIL_SOUND_WAITING);
    DWCi_BTNlEnable();
    gDwcUtilUsbState = DWC_UTIL_USB_LOOKING;
    DWCi_USBAPlSetCallback(scenesetusbready1_cbUsb);
    DWCi_ChangeScene(scenesetusbready1_procScene);
}

/* ---- The copy of a background (screen.c) ---- */

/* Loads row `source` of a palette to row `target`, at the next vertical
 * blank. */
void DWCi_SCREENlCopyPalette(const u8 *palette, s32 source, s32 target) {
    gDwcUtilScreen.palette = palette + (source << 5);
    gDwcUtilScreen.paletteTarget = (u8 *)((target << 5) + 0x05000000);
    DWCi_TSKlForm(DWC_UTIL_TASKS_VBLANK, target_0223b99c, NULL, DWC_UTIL_TASK_PRIORITY); /* screen_taskCopyPltt */
}

/* Task of the vertical blank: loads one row of the palette. */
void screen_taskCopyPltt(DwcUtilTask *task) {
    MIi_CpuCopy16(gDwcUtilScreen.palette, gDwcUtilScreen.paletteTarget, PALETTE_SIZE);
    DWCi_TSKlDelete(DWC_UTIL_TASKS_VBLANK, task);
}

/* Loads a whole palette at the next vertical blank. */
void DWCi_SCREENlSetPalette(const void *palette) {
    gDwcUtilScreen.palette = palette;
    DWCi_TSKlForm(DWC_UTIL_TASKS_VBLANK, target_0223b9f4, NULL, DWC_UTIL_TASK_PRIORITY); /* screen_taskSetPltt */
}

/* Task of the vertical blank: loads a whole palette. */
void screen_taskSetPltt(DwcUtilTask *task) {
    MIi_CpuCopy16(gDwcUtilScreen.palette, PALETTE_RAM, 0x200);
    DWCi_TSKlDelete(DWC_UTIL_TASKS_VBLANK, task);
}

/* ---- The scroll bar (scrollbar.c) ---- */

/* Moves the handle of the scroll bar. */
void DWCi_SBlSet(int position) {
    scrollbar_setPos(position);
}
