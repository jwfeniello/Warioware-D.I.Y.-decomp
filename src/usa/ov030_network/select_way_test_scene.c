#include "wwdiy/dwc_util.h"

extern const char str_char_jbBgStep3_ncg_l_02251630[];
extern const char str_char_ybBgStep3_ncl_l_02251648[];
extern const char str_char_xb4Multi_nsc_l_02251660[];

void scenesetselectap_procInit2(void);
void target_02239428(void); /* scenesetselectap_endScene1, below */
void scenesetselectap_endScene2(void);
void scenesetselectway_procInit2(void);
void scenesetselectway_endScene2(void);
void target_0223a3f4(void); /* scenesettest_initGraphics, below */
void scenesettest_initAc(void);
void target_0223a53c(void); /* scenesettest_procInit, below */
void scenesettest_procInit1(void);

/* ---- The three connections (scenesetselectap.c) ---- */

/* Once it is faded in, brings in the buttons. */
void scenesetselectap_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenesetselectap_procInit2);
}

/* Something was chosen. Going back also sends the step marks away. */
void scenesetselectap_endScene(void) {
    if (gDwcUtilSelectApPage.page->end == DWC_UTIL_SELECT_AP_BACK) {
        DWCi_STEPlEnd();
    }
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02239428); /* scenesetselectap_endScene1 */
}

/* Fades the page out. The buttons go when the next page has others: the USB
 * Connector or the settings of a connection in use. */
void scenesetselectap_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if ((gDwcUtilSelectApPage.page->end == DWC_UTIL_SELECT_AP_CHOSEN) &&
        ((gDwcUtilSelectApPage.focus == DWC_UTIL_USB_BUTTON) || (DWCi_SETTINGlGet()->setType != DWC_UTIL_SET_TYPE_UNUSED))) {
        DWCi_BTNlEnd();
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetselectap_endScene2);
}

/* ---- The ways to set up a connection (scenesetselectway.c) ---- */

/* Once it is faded in, brings in the buttons. */
void scenesetselectway_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenesetselectway_procInit2);
}

/* Fades the page out, with the buttons if a way was chosen. */
void scenesetselectway_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (gDwcUtilSelectWayPage.chosen != 0) {
        DWCi_BTNlEnd();
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetselectway_endScene2);
}

/* ---- "Testing connection..." (scenesettest.c) ---- */

/* Tests a connection. Value 3 of the scene says where from: 0 the list of
 * settings, 1 a finished setup, 2 the USB Connector. */
void DWCi_SceneSetTest(void) {
    s32 from;

    gDwcUtilTestPage.connected = 0;
    target_0223a3f4(); /* scenesettest_initGraphics */
    DWCi_GetParam2_(NULL, &from);
    if (from == 0) {
        /* "Now conducting a test to make sure you can connect using these settings..." */
        DWCi_COMMENTlDispEx(49, -1, 0);
    }
    DWCi_CMNlStep(2);
    if (from == 0) {
        DWCi_HLlLoadSet();
    }
    /* "Testing connection..." */
    DWCi_CMNlMsgDraw(44);
    DWCi_ANIMElInitEx(0);
    scenesettest_initAc();
    DWCi_ICONlInit(0);
    DWCi_SNDlPlay(DWC_UTIL_SOUND_TESTING);
    DWCi_ChangeScene(target_0223a53c); /* scenesettest_procInit */
}

/* Loads the background of the page. */
void scenesettest_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jbBgStep3_ncg_l_02251630, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_ybBgStep3_ncl_l_02251648, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_02251660, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Fades the page in, with the upper screen if its comment is new. */
void scenesettest_procInit(void) {
    s32 from;

    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_GetParam2_(NULL, &from);
    if (from == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
        DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_ChangeScene(scenesettest_procInit1);
}
