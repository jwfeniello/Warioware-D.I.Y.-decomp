#include "wwdiy/dwc_util.h"

extern const char str_char_xb4Multi_nsc_l_022514b8[];
extern const char str_char_xb4Multi_nsc_l_022514cc[];

void scenesetlistsave_procScene(void);
void target_02237ae4(void); /* scenesetrakubutton_initGraphics, below */
void scenesetrakubutton_procInit(void);
void scenesetrakubutton_procInit2(void);
void DWCUtilTestProgress_DisableButtons(void);
void target_02237d08(void); /* DWCUtilTestProgress_WaitFadeOut, below */
void DWCUtilTestProgress_WaitDialog(void);
void target_02237efc(void); /* scenesetrakubutton1_initGraphics, below */
void scenesetrakubutton1_procInit(void);
void scenesetrakubutton1_procInit2(void);
void scenesetrakubutton1_endScene(void);
void target_02238110(void); /* scenesetrakubutton1_endScene2, below */
void scenesetrakubutton1_procError(void);
void scenesetrakucomplete_initGraphics(void);
void scenesetrakucomplete_procInit(void);

/* ---- Saving the settings (scenesetlistsave.c) ---- */

/* Once it is faded in, says that the settings are saved. */
void scenesetlistsave_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    /* "Changes to settings have been saved." */
    DWCi_WINlInitEx(68, 5, 1, -1, 0);
    DWCi_ChangeScene(scenesetlistsave_procScene);
}

/* ---- Rakuraku, step 2 (scenesetrakubutton.c) ---- */

/* Is the lid closed? */
s32 scenesetrakubutton_isFold(void) {
    if (DWC_UTIL_LID_CLOSED) {
        return 1;
    }
    return 0;
}

/* Asks for the second press of the access point's button. */
void DWCi_SceneSetRakuButton(void) {
    gDwcUtilRakuButtonDone = 0;
    target_02237ae4(); /* scenesetrakubutton_initGraphics */
    DWCi_HLlLoadSet();
    DWCi_CMNlMsgDraw(37);
    DWCi_ANIMElInitEx(1);
    DWCi_ChangeScene(scenesetrakubutton_procInit);
}

/* Loads the background of the page. */
void scenesetrakubutton_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_022514b8, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void scenesetrakubutton_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(scenesetrakubutton_procInit2);
}

/* Fades the page out; the upper screen stays when the setup goes on. */
void DWCUtilTestProgress_FadeOut(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (gDwcUtilRakuButtonDone == 0) {
        DWCi_BTNlEnd();
    }
    if (gDwcUtilRakuButtonDone == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02237d08); /* DWCUtilTestProgress_WaitFadeOut */
}

/* Once it is faded out, goes on, or ends the setup and goes back to the ways
 * to connect. */
void DWCUtilTestProgress_WaitFadeOut(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if ((gDwcUtilRakuButtonDone == 0) && DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if (gDwcUtilRakuButtonDone == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilRakuButtonDone == 0) {
        DWCi_RAKUlEnd();
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(target_02237ec0); /* DWCi_SceneSetRakuButton1 */
}

/* Looks at the setup: 2 is the next step, 4 the time is over. */
void DWCUtilTestProgress_PollTest(void) {
    switch (DWCi_RAKUlGetState()) {
    case 2:
        gDwcUtilRakuButtonDone = 1;
        DWCi_ChangeScene(DWCUtilTestProgress_DisableButtons);
        break;
    case 4:
        gDwcUtilRakuButtonDone = 0;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
        DWCi_WINlInitEx(13, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(DWCUtilTestProgress_WaitDialog);
        break;
    }
}

/* ---- Rakuraku, step 3 (scenesetrakubutton1.c) ---- */

/* Is the lid closed? */
s32 scenesetrakubutton1_isFold(void) {
    if (DWC_UTIL_LID_CLOSED) {
        return 1;
    }
    return 0;
}

/* Waits for the settings from the access point. */
void DWCi_SceneSetRakuButton1(void) {
    gDwcUtilRakuConnectDone = 0;
    target_02237efc(); /* scenesetrakubutton1_initGraphics */
    DWCi_HLlLoadSet();
    DWCi_CMNlMsgDraw(42);
    DWCi_ANIMElInitEx(2);
    DWCi_ChangeScene(scenesetrakubutton1_procInit);
}

/* Loads the background of the page. */
void scenesetrakubutton1_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_022514cc, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void scenesetrakubutton1_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(scenesetrakubutton1_procInit2);
}

/* Fades the page out; the upper screen stays when the setup worked. */
void scenesetrakubutton1_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    DWCi_BTNlEnd();
    if (gDwcUtilRakuConnectDone == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02238110); /* scenesetrakubutton1_endScene2 */
}

/* Once it is faded out, ends the setup, then shows the success or goes back
 * to the ways to connect. */
void scenesetrakubutton1_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if ((gDwcUtilRakuConnectDone == 0) && DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if (gDwcUtilRakuConnectDone == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_RAKUlEnd();
    if (gDwcUtilRakuConnectDone == 0) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(target_022382f0); /* DWCi_SceneSetRakuComplete */
}

/* Looks at the setup: 3 the settings have come, 4 the time is over, 5 the
 * access point's security cannot be used. */
void scenesetrakubutton1_checkRaku(void) {
    switch (DWCi_RAKUlGetState()) {
    case 3:
        gDwcUtilRakuConnectDone = 1;
        DWCi_SNDlStop();
        DWCi_RAKUlSetResult();
        DWCi_ChangeScene(scenesetrakubutton1_endScene);
        break;
    case 4:
        gDwcUtilRakuConnectDone = 0;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
        DWCi_WINlInitEx(13, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetrakubutton1_procError);
        break;
    case 5:
        gDwcUtilRakuConnectDone = 0;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_FAILURE);
        /* "The access point's security settings are not supported by the Nintendo DS. For ..." */
        DWCi_WINlInitEx(14, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetrakubutton1_procError);
        break;
    }
}

/* ---- Rakuraku worked (scenesetrakucomplete.c) ---- */

/* Tells that the setup worked. */
void DWCi_SceneSetRakuComplete(void) {
    gDwcUtilRakuDoneFrames = 0;
    scenesetrakucomplete_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_CMNlMsgDraw(38);
    DWCi_SNDlPlay(DWC_UTIL_SOUND_SUCCESS);
    DWCi_ChangeScene(scenesetrakucomplete_procInit);
}
