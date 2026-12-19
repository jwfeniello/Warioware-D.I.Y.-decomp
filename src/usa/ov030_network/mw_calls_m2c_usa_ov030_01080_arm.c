/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetlistsave_procInit1 ov030_02237970_usa_m2c
#define scenesetrakubutton_isFold ov030_02237a88_usa_m2c
#define DWCi_SceneSetRakuButton ov030_02237aa8_usa_m2c
#define scenesetrakubutton_initGraphics ov030_02237ae4_usa_m2c
#define scenesetrakubutton_procInit1 ov030_02237b98_usa_m2c
#define DWCUtilTestProgress_FadeOut ov030_02237c94_usa_m2c
#define DWCUtilTestProgress_WaitFadeOut ov030_02237d08_usa_m2c
#define DWCUtilTestProgress_PollTest ov030_02237dd0_usa_m2c
#define scenesetrakubutton1_isFold ov030_02237ea0_usa_m2c
#define DWCi_SceneSetRakuButton1 ov030_02237ec0_usa_m2c
#define scenesetrakubutton1_initGraphics ov030_02237efc_usa_m2c
#define scenesetrakubutton1_procInit1 ov030_02237fb0_usa_m2c
#define scenesetrakubutton1_endScene1 ov030_022380ac_usa_m2c
#define scenesetrakubutton1_endScene2 ov030_02238110_usa_m2c
#define scenesetrakubutton1_checkRaku ov030_022381cc_usa_m2c
#define DWCi_SceneSetRakuComplete ov030_022382f0_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlCheck target_022429bc
#define gDwcUtilRakuButtonDone target_02255758
#define gDwcUtilRakuConnectDone target_0225575c
#define DWCi_WINlInitEx target_0223e494
#define DWCi_EFFlFade target_022429e0
#define DWCi_SetParam_ target_0222de38
#define DWCi_SNDlStop target_0223d248
#define DWCi_SNDlPlay target_0223d1e0
#define scenesetrakubutton1_procError target_022382a4
#define DWCi_HLlLoadSet target_0222a37c
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlDisable target_02229820
#define str_char_xb4Multi_nsc_l_022514b8 target_022514b8
#define str_char_xb4Multi_nsc_l_022514cc target_022514cc
#define scenesetlistsave_procScene target_022379c0
#define scenesetrakubutton_procInit target_02237b64
#define scenesetrakubutton_procInit2 target_02237bc4
#define DWCUtilTestProgress_DisableButtons target_02237c74
#define DWCUtilTestProgress_WaitDialog target_02237e54
#define scenesetrakubutton1_procInit target_02237f7c
#define scenesetrakubutton1_procInit2 target_02237fdc
#define scenesetrakubutton1_endScene target_0223808c
#define scenesetrakucomplete_initGraphics target_0223832c
#define scenesetrakucomplete_procInit target_022383ac
#define DWCi_ANIMElInitEx target_02229494
#define DWCi_CMNlLoadResource target_02229e60
#define GX_LoadBG2Scr target_02091c04
#define DWCi_CMNlButton target_02229ef0
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_ANIMElEnd target_02229564
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_RAKUlEnd target_0222e50c
#define DWCi_SceneSetSelectWay target_02239bb0
#define DWCi_RAKUlGetState target_0222e530
#define DWCi_RAKUlSetResult target_0222e5ec
#define gDwcUtilRakuDoneFrames target_02255760
/* NAMES END */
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
