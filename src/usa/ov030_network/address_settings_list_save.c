#include "wwdiy/dwc_util.h"

void DWCUtilAddressSettings_ChooseItem(int item);
int DWCUtilAddressSettings_HandleTouch(void);
void scenesetlist_moveFocus(int direction);
u32 FX_DivS32(int dividend, int divisor);

extern const char str_char_jbBgStep3_ncg_l_02251474[];
extern const char str_char_ybBgStep3_ncl_l_0225148c[];
extern const char str_char_xb4None_nsc_l_022514a4[];

void DWCUtilAddressSettings_StartExit(void);
void scenesetlist_taskUp(void);
void scenesetlist_taskDown(void);
void scenesetlist_procError1(void);

/* ---- The list of settings (scenesetlist.c) ---- */

/* Puts the list at its start when the settings are opened, not when coming
 * back from one. */
void DWCUtilAddressSettings_InitCursor(void) {
    s32 from;

    DWCi_SETTINGlGet();
    DWCi_GetParam2_(NULL, &from);
    if (from != 0) {
        return;
    }
    gDwcUtilSettingsList.scroll = 0;
    gDwcUtilSettingsList.focus = 0;
    gDwcUtilSettingsList.row = 0;
}

/* The stylus, then the keys: A chooses, B goes back, L and R scroll, the pad
 * moves the cursor. The end of the list plays its sound once for each press. */
void DWCUtilAddressSettings_HandleInput(void) {
    if ((gDwcUtilSettingsList.list->scrollTask == NULL) && (gDwcUtilSettingsList.list->dragging == 0)) {
        if (DWCUtilAddressSettings_HandleTouch()) {
            return;
        }
        if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_A)) {
            DWCUtilAddressSettings_ChooseItem(gDwcUtilSettingsList.focus);
            return;
        }
        if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
            DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
            gDwcUtilSettingsList.list->chosen = DWC_UTIL_ITEM_BACK;
            DWCi_ChangeScene(DWCUtilAddressSettings_StartExit);
            return;
        }
        if (DWCi_IPTlCheckRepeat(DWC_UTIL_KEY_L)) {
            if (gDwcUtilSettingsList.scroll == DWC_UTIL_SETTINGS_SCROLL_MAX) {
                if (gDwcUtilSettingsList.list->atEnd != 0) {
                    return;
                }
                DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
                gDwcUtilSettingsList.list->atEnd = 1;
                return;
            }
            DWCi_SNDlPlay(DWC_UTIL_SOUND_SCROLL);
            gDwcUtilSettingsList.list->scrollTask = DWCi_TSKlForm(DWC_UTIL_TASKS_FRAME, scenesetlist_taskDown,
                                                                  NULL, DWC_UTIL_TASK_PRIORITY);
            return;
        }
        if (DWCi_IPTlCheckRelease(DWC_UTIL_KEY_L)) {
            gDwcUtilSettingsList.list->atEnd = 0;
            return;
        }
        if (DWCi_IPTlCheckRepeat(DWC_UTIL_KEY_R)) {
            if (gDwcUtilSettingsList.scroll == 0) {
                if (gDwcUtilSettingsList.list->atEnd != 0) {
                    return;
                }
                DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
                gDwcUtilSettingsList.list->atEnd = 1;
                return;
            }
            DWCi_SNDlPlay(DWC_UTIL_SOUND_SCROLL);
            gDwcUtilSettingsList.list->scrollTask = DWCi_TSKlForm(DWC_UTIL_TASKS_FRAME, scenesetlist_taskUp,
                                                                  NULL, DWC_UTIL_TASK_PRIORITY);
            return;
        }
        if (DWCi_IPTlCheckRelease(DWC_UTIL_KEY_R)) {
            gDwcUtilSettingsList.list->atEnd = 0;
            return;
        }
        if (DWCi_IPTlCheckRepeat(DWC_UTIL_KEY_UP)) {
            scenesetlist_moveFocus(DWC_UTIL_UP);
            return;
        }
        if (DWCi_IPTlCheckRelease(DWC_UTIL_KEY_UP)) {
            gDwcUtilSettingsList.list->atEnd = 0;
            return;
        }
        if (DWCi_IPTlCheckRepeat(DWC_UTIL_KEY_DOWN)) {
            scenesetlist_moveFocus(DWC_UTIL_DOWN);
            return;
        }
        if (DWCi_IPTlCheckRelease(DWC_UTIL_KEY_DOWN)) {
            gDwcUtilSettingsList.list->atEnd = 0;
            return;
        }
        if (DWCi_IPTlCheckRepeat(DWC_UTIL_KEY_LEFT)) {
            scenesetlist_moveFocus(DWC_UTIL_LEFT);
            return;
        }
        if (!DWCi_IPTlCheckRepeat(DWC_UTIL_KEY_RIGHT)) {
            return;
        }
        scenesetlist_moveFocus(DWC_UTIL_RIGHT);
    }
}

/* The place on the screen (0-3) of a row of the list, or -1 when it is
 * scrolled away. */
s32 scenesetlist_calcColumnIdx(u8 row) {
    s32 place;
    u32 shown;

    shown = FX_DivS32(gDwcUtilSettingsList.scroll, DWC_UTIL_SETTINGS_ROW_HEIGHT);
    place = 0;
    do {
        if (shown == row) {
            return place;
        }
        place += 1;
        shown += 1;
    } while (place < 4);
    return -1;
}

/* Closes the message window and restores the palette that the window
 * darkened. */
void scenesetlist_procError(void) {
    if (DWCi_WINlGet() != DWC_UTIL_WINDOW_FIRST) {
        return;
    }
    DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
    DWCi_WINlEnd();
    DWCi_SCREENlSetPalette(gDwcUtilSettingsList.list->palettes[0]);
    DWCi_ChangeScene(scenesetlist_procError1);
}

/* Says where "back" leads: 0 to the connections, else to the ways to
 * connect. */
void DWCi_SetListReturn(s8 returnTo) {
    gDwcUtilSettingsList.returnTo = returnTo;
}

/* ---- Saving the settings (scenesetlistsave.c) ---- */

/* Loads the background of the page. */
void scenesetlistsave_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jbBgStep3_ncg_l_02251474, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_ybBgStep3_ncl_l_0225148c, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_xb4None_nsc_l_022514a4, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}
