#include "wwdiy/dwc_util.h"

extern const char str_char_yb5Multi_nsc_l_02251234[];
extern const char str_char_yb5Multi_nsc_l_02251248[];
extern const char str_char_jb5Move_nsc_l[];
extern const char str_char_yb5Multi_nsc_l_02251270[];

void sceneoptmovconfirm1_endScene2(void);
void target_02230b0c(void); /* sceneoptmovdisconnect_initGraphics, below */
void sceneoptmovdisconnect_procInit(void);
void target_02230d00(void); /* sceneoptmovfailure_initGraphics, below */
void target_02230d80(void); /* sceneoptmovfailure_procInit, below */
void target_02230de8(void); /* sceneoptmovfailure_procInit1, below */
void sceneoptmovfailure_procInit2(void);
void sceneoptmovfailure_endScene2(void);
void target_022312cc(void); /* sceneoptmovuser_endScene1, below */
void target_02231328(void); /* sceneoptmovuser_endScene2, below */
void target_02231470(void); /* sceneoptmovwait_initGraphics, below */
void sceneoptmovwait_procInit(void);
void DWCUtilPageMulti5_WaitButtons(void);
void DWCUtilPageMulti5_OnMoveEvent(int event);

/* ---- "It will be erased on this system. Proceed?" (sceneoptmovconfirm1.c) ---- */

/* Fades the page out; the upper screen stays when going on. */
void sceneoptmovconfirm1_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    DWCi_BTNlEnd();
    if (gDwcUtilMoveConfirmed == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(sceneoptmovconfirm1_endScene2);
}

/* ---- The other console cancelled the transfer (sceneoptmovdisconnect.c) ---- */

/* Tells that the other console cancelled the transfer. */
void DWCi_SceneOptMovDisconnect(void) {
    gDwcUtilMoveNoticeFrames = 0;
    target_02230b0c(); /* sceneoptmovdisconnect_initGraphics */
    /* "The data transfer was cancelled by the destination Nintendo DS." */
    DWCi_CMNlMsgDraw(33);
    DWCi_ChangeScene(sceneoptmovdisconnect_procInit);
}

/* Loads the background of the page. */
void sceneoptmovdisconnect_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_yb5Multi_nsc_l_02251234, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* ---- The transfer failed: again? (sceneoptmovfailure.c) ---- */

/* Tells that the transfer failed and asks whether to try again. */
void DWCi_SceneOptMovFailure(void) {
    target_02230d00(); /* sceneoptmovfailure_initGraphics */
    /* "Nintendo WFC configuration could not be transferred. Attempt to transfer again?" */
    DWCi_CMNlMsgDraw(32);
    /* "This utility transfers the Wi-Fi ID and connection settings saved on this ..." */
    gDwcUtilMoveFailurePage.commentShown = DWCi_COMMENTlDispEx(60, -1, 0);
    DWCi_ChangeScene(target_02230d80); /* sceneoptmovfailure_procInit */
}

/* Loads the background of the page. */
void sceneoptmovfailure_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_yb5Multi_nsc_l_02251248, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Fades the page in; the upper screen only if its comment is new. */
void sceneoptmovfailure_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilMoveFailurePage.commentShown != 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
        DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_ChangeScene(target_02230de8); /* sceneoptmovfailure_procInit1 */
}

/* Once it is faded in, brings in the buttons. */
void sceneoptmovfailure_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(3);
    DWCi_ChangeScene(sceneoptmovfailure_procInit2);
}

/* Fades the page out; the upper screen stays when trying again. */
void sceneoptmovfailure_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    DWCi_BTNlEnd();
    if (gDwcUtilMoveFailurePage.retry == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(sceneoptmovfailure_endScene2);
}

/* ---- "Transfer Nintendo WFC configuration?" (sceneoptmovuser.c) ---- */

/* Loads the background of the page. */
void sceneoptmovuser_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jb5Move_nsc_l, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once the message window is gone, fades the page out; the upper screen
 * stays when the transfer begins. */
void DWCUtilPageMove_FadeOut(void) {
    if (DWCi_WINlIsInit()) {
        return;
    }
    if (gDwcUtilMoveUserPage.confirmed == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_022312cc); /* sceneoptmovuser_endScene1 */
}

/* Once it is faded out, lets the transfer begin, or ends the wireless part. */
void sceneoptmovuser_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if ((gDwcUtilMoveUserPage.ended == 0) && (gDwcUtilMoveUserPage.confirmed == 1)) {
        DWCi_MOVlAdmitChild();
    } else {
        DWCi_MOVlEnd();
    }
    DWCi_ChangeScene(target_02231328); /* sceneoptmovuser_endScene2 */
}

/* Goes on: to the failure page if the other console went away, to the
 * transfer, or back to the options menu. */
void sceneoptmovuser_endScene2(void) {
    if (((gDwcUtilMoveUserPage.ended != 0) || (gDwcUtilMoveUserPage.confirmed == 0)) && !DWCi_MOVlIsEnd()) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilMoveUserPage.confirmed == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_SetParam_(0, 1);
    if (gDwcUtilMoveUserPage.ended != 0) {
        DWCi_ChangeScene(target_02230cc4); /* DWCi_SceneOptMovFailure */
        return;
    }
    if (gDwcUtilMoveUserPage.confirmed == 0) {
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
        return;
    }
    DWCi_ChangeScene(DWCi_SceneOptMovComm);
}

/* ---- Waiting for the other console (sceneoptmovwait.c) ---- */

/* Is the lid closed? */
s32 sceneoptmovwait_isFold(void) {
    if (DWC_UTIL_LID_CLOSED) {
        return 1;
    }
    return 0;
}

/* Offers the transfer program for download and waits for another console. */
void DWCi_SceneOptMovWait(void) {
    DWCi_MOVlInit(DWCUtilPageMulti5_OnMoveEvent);
    gDwcUtilMoveWaitResult = DWC_UTIL_MOVE_WAIT_CANCELLED;
    target_02231470(); /* sceneoptmovwait_initGraphics */
    /* "Awaiting a response from the destination Nintendo DS. Choose DS Download Play ..." */
    DWCi_CMNlMsgDraw(28);
    DWCi_ANIMElInitEx(0);
    DWCi_SNDlPlay(DWC_UTIL_SOUND_WAITING);
    DWCi_ChangeScene(sceneoptmovwait_procInit);
}

/* Loads the background of the page. */
void sceneoptmovwait_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_yb5Multi_nsc_l_02251270, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void sceneoptmovwait_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(DWCUtilPageMulti5_WaitButtons);
}
