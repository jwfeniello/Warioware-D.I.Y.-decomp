/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetselectap_procInit1 ov030_0223913c_usa_m2c
#define scenesetselectap_endScene ov030_022393ec_usa_m2c
#define scenesetselectap_endScene1 ov030_02239428_usa_m2c
#define scenesetselectway_procInit1 ov030_02239e14_usa_m2c
#define scenesetselectway_endScene1 ov030_0223a088_usa_m2c
#define DWCi_SceneSetTest ov030_0223a368_usa_m2c
#define scenesettest_initGraphics ov030_0223a3f4_usa_m2c
#define scenesettest_procInit ov030_0223a53c_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlCheck target_022429bc
#define DWCi_EFFlFade target_022429e0
#define gDwcUtilSelectApPage target_0225576c
#define DWCi_CMNlLoadResource target_02229e60
#define str_char_jbBgStep3_ncg_l_02251630 target_02251630
#define str_char_ybBgStep3_ncl_l_02251648 target_02251648
#define str_char_xb4Multi_nsc_l_02251660 target_02251660
#define scenesetselectap_procInit2 target_02239178
#define scenesetselectap_endScene2 target_022394ac
#define scenesetselectway_procInit2 target_02239e50
#define scenesetselectway_endScene2 target_0223a0ec
#define scenesettest_initAc target_0223a49c
#define scenesettest_procInit1 target_0223a5a8
#define DWCi_CMNlButton target_02229ef0
#define DWCi_BTNlEnd target_02229764
#define DWCi_GetParam2_ target_0222de88
#define DWCi_GXlVisible target_022434d0
#define DWCi_STEPlEnd target_0223d7c8
#define DWCi_BTNlDisable target_02229820
#define DWCi_EFFlWait target_02242be0
#define DWCi_SETTINGlGet target_0223c5d8
#define gDwcUtilSelectWayPage target_02255774
#define gDwcUtilTestPage target_0225577c
#define DWCi_COMMENTlDispEx target_02229cf4
#define DWCi_CMNlStep target_02229ea0
#define DWCi_HLlLoadSet target_0222a37c
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_ANIMElInitEx target_02229494
#define DWCi_ICONlInit target_0222a3ec
#define DWCi_SNDlPlay target_0223d1e0
#define GX_LoadBG2Char target_02091e44
#define GX_LoadBGPltt target_0209182c
#define GX_LoadBG2Scr target_02091c04
/* NAMES END */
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
