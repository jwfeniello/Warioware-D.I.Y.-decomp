/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetrakucomplete_initGraphics ov030_0223832c_usa_m2c
#define scenesetrakuready_isFold ov030_022384f8_usa_m2c
#define DWCUtilTestStart_Init ov030_02238518_usa_m2c
#define scenesetrakuready_initGraphics ov030_02238574_usa_m2c
#define scenesetrakuready_procInit1 ov030_02238670_usa_m2c
#define scenesetrakuready_endScene1 ov030_02238780_usa_m2c
#define scenesetrakuready_endScene2 ov030_022387f4_usa_m2c
#define scenesetrakuready_checkRaku ov030_022388bc_usa_m2c
#define DWCi_SceneSetSearch ov030_0223898c_usa_m2c
#define scenesetsearch_initGraphics ov030_022389f4_usa_m2c
#define scenesetsearch_procInit1 ov030_02238af0_usa_m2c
#define scenesetsearch_endScene2 ov030_02238d58_usa_m2c
#define DWCi_SceneSetSelectAp ov030_02238e70_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlCheck target_022429bc
#define gDwcUtilRakuReadyDone target_02255764
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_GXlInvisible target_02243524
#define DWCi_SetParam_ target_0222de38
#define GX_LoadBG2Scr target_02091c04
#define DWCi_COMMENTlDispEx target_02229cf4
#define DWCi_CMNlStep target_02229ea0
#define DWCi_SNDlPlay target_0223d1e0
#define gDwcUtilSearchPage target_02255768
#define str_char_xb4Multi_nsc_l_022514e0 target_022514e0
#define str_char_jbBgStep3_ncg_l_022514f4 target_022514f4
#define str_char_ybBgStep3_ncl_l_0225150c target_0225150c
#define str_char_xb4Multi_nsc_l_02251524 target_02251524
#define str_char_jbBgStep3_ncg_l_02251538 target_02251538
#define str_char_ybBgStep3_ncl_l_02251550 target_02251550
#define str_char_xb4Multi_nsc_l_02251568 target_02251568
#define scenesetrakuready_procInit target_0223861c
#define scenesetrakuready_procInit2 target_022386b0
#define scenesetrakuready_endScene target_02238760
#define scenesetrakuready_procError target_02238940
#define scenesetsearch_procInit target_02238a9c
#define scenesetsearch_procInit2 target_02238b2c
#define scenesetselectap_initGraphics target_02238ed0
#define scenesetselectap_initObj target_02238fe0
#define scenesetselectap_procInit target_022390e8
#define scenesetselectap_dispFocus target_02239650
#define DWCi_HLlLoadSet target_0222a37c
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_ANIMElInitEx target_02229494
#define GX_LoadBG2Char target_02091e44
#define GX_LoadBGPltt target_0209182c
#define DWCi_CMNlButton target_02229ef0
#define DWCi_EFFlFade target_022429e0
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_ANIMElEnd target_02229564
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SceneSetSelectWay target_02239bb0
#define DWCi_RAKUlInit target_0222e4a0
#define DWCi_BTNlEnd target_02229764
#define DWCi_RAKUlEnd target_0222e50c
#define DWCi_SceneSetRakuButton target_02237aa8
#define DWCi_RAKUlGetState target_0222e530
#define DWCi_SNDlStop target_0223d248
#define DWCi_WINlInitEx target_0223e494
#define DWCi_BTNlDisable target_02229820
#define DWCi_SEARCHlInit target_0223c0e8
#define DWCi_SEARCHlBegin target_0223c150
#define DWCi_SEARCHlStop target_0223c250
#define DWCi_SEARCHlEnd target_0223c11c
#define DWCi_SETTINGlSetSetting target_0223c9fc
#define DWCi_SETTINGlGet target_0223c5d8
#define DWCi_SetParam2_ target_0222de74
#define DWCi_SceneSetApList target_02231fac
#define DWCi_HEAPlAllocEx target_022438b4
#define gDwcUtilSelectApPage target_0225576c
#define DWCi_HLlLoad target_0222a320
/* NAMES END */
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
