/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilTopMenu_MoveWaitFadeOut ov030_02230238_usa_m2c
#define DWCUtilTopMenu_OnMoveEvent ov030_022302cc_usa_m2c
#define sceneoptmovcomplete_procInit1 ov030_02230410_usa_m2c
#define DWCUtilTopMenu_InstructionsWaitFadeIn ov030_02230620_usa_m2c
#define DWCi_SceneOptMovConfirm1 ov030_02230790_usa_m2c
#define sceneoptmovconfirm1_initGraphics ov030_022307d8_usa_m2c
#define sceneoptmovconfirm1_procInit1 ov030_022308ac_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlCheck target_022429bc
#define gDwcUtilMoveResult target_02255714
#define DWCi_SNDlStop target_0223d248
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_CMNlButton target_02229ef0
#define str_char_yb5Multi_nsc_l_02251220 target_02251220
#define DWCUtilTopMenu_MoveFadeOut target_02230210
#define sceneoptmovcomplete_procInit2 target_0223043c
#define DWCUtilTopMenu_InstructionsWaitButtons target_0223065c
#define sceneoptmovconfirm1_procInit target_02230858
#define sceneoptmovconfirm1_procInit2 target_022308d8
#define DWCi_MOVlIsEnd target_0222e1a8
#define DWCi_ICONlEnd target_0222a4a4
#define DWCi_ANIMElEnd target_02229564
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_GXlInvisible target_02243524
#define DWCi_SetParam_ target_0222de38
#define DWCi_SceneOptMovFailure target_02230cc4
#define DWCi_SceneOptMovDisconnect target_02230adc
#define DWCi_SceneOptMovComplete target_02230354
#define DWCi_SETTINGlEraseAll target_0223ce28
#define DWCi_MOVlChangeCallback target_0222e1c4
#define DWCi_MOVlEnd target_0222e14c
#define gDwcUtilMoveConfirmed target_02255718
#define DWCi_HLlLoad target_0222a320
#define DWCi_COMMENTlDispEx target_02229cf4
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_CMNlLoadResource target_02229e60
#define GX_LoadBG2Scr target_02091c04
/* NAMES END */
#include "wwdiy/dwc_util.h"

extern const char str_char_yb5Multi_nsc_l_02251220[];

void DWCUtilTopMenu_MoveFadeOut(void);
void sceneoptmovcomplete_procInit2(void);
void DWCUtilTopMenu_InstructionsWaitButtons(void);
void target_022307d8(void); /* sceneoptmovconfirm1_initGraphics, below */
void sceneoptmovconfirm1_procInit(void);
void sceneoptmovconfirm1_procInit2(void);

/* ---- "Transferring Nintendo WFC configuration" (sceneoptmovcomm.c) ---- */

/* Once the transfer has ended and the page is faded out, tells the result. */
void DWCUtilTopMenu_MoveWaitFadeOut(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if (!DWCi_MOVlIsEnd()) {
        return;
    }
    DWCi_ICONlEnd();
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_SetParam_(0, 1);
    if (gDwcUtilMoveResult == DWC_UTIL_MOVE_RESULT_FAILED) {
        DWCi_ChangeScene(DWCi_SceneOptMovFailure);
        return;
    }
    if (gDwcUtilMoveResult == DWC_UTIL_MOVE_RESULT_CANCELLED) {
        DWCi_ChangeScene(DWCi_SceneOptMovDisconnect);
        return;
    }
    DWCi_ChangeScene(DWCi_SceneOptMovComplete);
}

/* Called when the transfer ends. If it worked, this console's configuration
 * is erased, since it must not exist twice. */
void DWCUtilTopMenu_OnMoveEvent(int event) {
    if (event == DWC_UTIL_MOVE_DONE) {
        DWCi_SETTINGlEraseAll();
        gDwcUtilMoveResult = DWC_UTIL_MOVE_RESULT_DONE;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_SUCCESS);
    } else if (event == DWC_UTIL_MOVE_ENDED) {
        gDwcUtilMoveResult = DWC_UTIL_MOVE_RESULT_CANCELLED;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_FAILURE);
    } else {
        gDwcUtilMoveResult = DWC_UTIL_MOVE_RESULT_FAILED;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_FAILURE);
    }
    DWCi_MOVlChangeCallback(NULL);
    DWCi_MOVlEnd();
    DWCi_ChangeScene(DWCUtilTopMenu_MoveFadeOut);
}

/* ---- The configuration has been transferred (sceneoptmovcomplete.c) ---- */

/* Once it is faded in, brings in the buttons. */
void sceneoptmovcomplete_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(5);
    DWCi_ChangeScene(sceneoptmovcomplete_procInit2);
}

/* ---- What the transfer does (sceneoptmovconfirm.c) ---- */

/* Once it is faded in, brings in the buttons. */
void DWCUtilTopMenu_InstructionsWaitFadeIn(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(4);
    DWCi_ChangeScene(DWCUtilTopMenu_InstructionsWaitButtons);
}

/* ---- "It will be erased on this system. Proceed?" (sceneoptmovconfirm1.c) ---- */

/* Asks whether to go on, as the configuration will be erased here. */
void DWCi_SceneOptMovConfirm1(void) {
    gDwcUtilMoveConfirmed = 0;
    target_022307d8(); /* sceneoptmovconfirm1_initGraphics */
    DWCi_HLlLoad(19);
    /* "This utility transfers the Wi-Fi ID and connection settings saved on this ..." */
    DWCi_COMMENTlDispEx(60, -1, 0);
    /* "The Nintendo WFC configuration on this system will be erased once it has been ..." */
    DWCi_CMNlMsgDraw(27);
    DWCi_ChangeScene(sceneoptmovconfirm1_procInit);
}

/* Loads the background of the page. */
void sceneoptmovconfirm1_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_yb5Multi_nsc_l_02251220, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void sceneoptmovconfirm1_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(3);
    DWCi_ChangeScene(sceneoptmovconfirm1_procInit2);
}
