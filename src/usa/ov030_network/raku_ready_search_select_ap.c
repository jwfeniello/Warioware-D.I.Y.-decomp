#include "wwdiy/dwc_util.h"

extern const char str_char_xb4Multi_nsc_l_022514e0[];
extern const char str_char_jbBgStep3_ncg_l_022514f4[];
extern const char str_char_ybBgStep3_ncl_l_0225150c[];
extern const char str_char_xb4Multi_nsc_l_02251524[];
extern const char str_char_jbBgStep3_ncg_l_02251538[];
extern const char str_char_ybBgStep3_ncl_l_02251550[];
extern const char str_char_xb4Multi_nsc_l_02251568[];

void target_02238574(void); /* scenesetrakuready_initGraphics, below */
void scenesetrakuready_procInit(void);
void scenesetrakuready_procInit2(void);
void scenesetrakuready_endScene(void);
void target_022387f4(void); /* scenesetrakuready_endScene2, below */
void scenesetrakuready_procError(void);
void target_022389f4(void); /* scenesetsearch_initGraphics, below */
void scenesetsearch_procInit(void);
void scenesetsearch_procInit2(void);
void scenesetselectap_initGraphics(void);
void scenesetselectap_initObj(void);
void scenesetselectap_procInit(void);
void scenesetselectap_dispFocus(void);

/* ---- Rakuraku worked (scenesetrakucomplete.c) ---- */

/* Loads the background of the page. */
void scenesetrakucomplete_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_022514e0, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* ---- Rakuraku, step 1 (scenesetrakuready.c) ---- */

/* Is the lid closed? */
s32 scenesetrakuready_isFold(void) {
    if (DWC_UTIL_LID_CLOSED) {
        return 1;
    }
    return 0;
}

/* Asks for the first press of the access point's button. */
void DWCUtilTestStart_Init(void) {
    gDwcUtilRakuReadyDone = 0;
    target_02238574(); /* scenesetrakuready_initGraphics */
    DWCi_HLlLoadSet();
    DWCi_COMMENTlDispEx(55, -1, 0);
    DWCi_CMNlStep(2);
    DWCi_CMNlMsgDraw(36);
    DWCi_ANIMElInitEx(0);
    DWCi_SNDlPlay(DWC_UTIL_SOUND_WAITING);
    DWCi_ChangeScene(scenesetrakuready_procInit);
}

/* Loads the background of the page. */
void scenesetrakuready_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jbBgStep3_ncg_l_022514f4, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_ybBgStep3_ncl_l_0225150c, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_02251524, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, starts the setup and brings in the button. */
void scenesetrakuready_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_RAKUlInit();
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(scenesetrakuready_procInit2);
}

/* Fades the page out; the upper screen stays when the setup goes on. */
void scenesetrakuready_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (gDwcUtilRakuReadyDone == 0) {
        DWCi_BTNlEnd();
    }
    if (gDwcUtilRakuReadyDone == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_022387f4); /* scenesetrakuready_endScene2 */
}

/* Once it is faded out, goes on, or ends the setup and goes back to the ways
 * to connect. */
void scenesetrakuready_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if ((gDwcUtilRakuReadyDone == 0) && DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if (gDwcUtilRakuReadyDone == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilRakuReadyDone == 0) {
        DWCi_RAKUlEnd();
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(DWCi_SceneSetRakuButton);
}

/* Looks at the setup: 1 is the next step, 4 the time is over. */
void scenesetrakuready_checkRaku(void) {
    switch (DWCi_RAKUlGetState()) {
    case 1:
        gDwcUtilRakuReadyDone = 1;
        DWCi_ChangeScene(scenesetrakuready_endScene);
        break;
    case 4:
        gDwcUtilRakuReadyDone = 0;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
        DWCi_WINlInitEx(13, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetrakuready_procError);
        break;
    }
}

/* ---- "Searching for an access point..." (scenesetsearch.c) ---- */

/* Starts searching for access points. */
void DWCi_SceneSetSearch(void) {
    gDwcUtilSearchPage.frames = 0;
    gDwcUtilSearchPage.result = DWC_UTIL_SEARCH_CANCELLED;
    target_022389f4(); /* scenesetsearch_initGraphics */
    /* "Searching for an access point..." */
    DWCi_COMMENTlDispEx(51, -1, 0);
    DWCi_HLlLoadSet();
    DWCi_CMNlStep(2);
    /* "Searching for an access point..." */
    DWCi_CMNlMsgDraw(51);
    DWCi_ANIMElInitEx(0);
    DWCi_SEARCHlInit();
    DWCi_SEARCHlBegin();
    DWCi_SNDlPlay(DWC_UTIL_SOUND_SEARCHING);
    DWCi_ChangeScene(scenesetsearch_procInit);
}

/* Loads the background of the page. */
void scenesetsearch_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jbBgStep3_ncg_l_02251538, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_ybBgStep3_ncl_l_02251550, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_02251568, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void scenesetsearch_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(scenesetsearch_procInit2);
}

/* Once it is faded out and the search has ended, shows the list, or goes
 * back to the ways to connect. */
void scenesetsearch_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    while (!DWCi_SEARCHlStop()) {
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    DWCi_COMMENTlDelete();
    DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilSearchPage.result != DWC_UTIL_SEARCH_FOUND) {
        DWCi_SEARCHlEnd();
        DWCi_SETTINGlSetSetting(DWCi_SETTINGlGet()->connection);
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_SetParam2_(0, 0);
    DWCi_ChangeScene(DWCi_SceneSetApList);
}

/* ---- The three connections (scenesetselectap.c) ---- */

/* Shows the three connections and the USB Connector. */
void DWCi_SceneSetSelectAp(void) {
    DwcUtilSelectAp *page;

    page = DWCi_HEAPlAllocEx(sizeof(DwcUtilSelectAp), 4);
    gDwcUtilSelectApPage.page = page;
    page->end = 0;
    scenesetselectap_initGraphics();
    DWCi_HLlLoad(1);
    /* "Save settings for up to three wireless connections or use the optional ..." */
    DWCi_COMMENTlDispEx(47, -1, 0);
    DWCi_CMNlStep(0);
    scenesetselectap_initObj();
    scenesetselectap_dispFocus();
    DWCi_ChangeScene(scenesetselectap_procInit);
}
