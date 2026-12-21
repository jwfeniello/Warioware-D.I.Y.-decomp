#include "wwdiy/dwc_util.h"

extern const char str_char_jbBgStep3_ncg_l_02251284[];
extern const char str_char_ybBgStep3_ncl_l_0225129c[];
extern const char str_char_xb4Multi_nsc_l_022512b4[];
extern const char str_char_xb4Multi_nsc_l_022512c8[];

void target_022315f0(void); /* DWCUtilPageMulti5_DisableButtons, below */
void target_02231628(void); /* DWCUtilPageMulti5_FadeOut, below */
void DWCUtilPageMulti5_WaitFadeOut(void);
void target_0223187c(void); /* scenesetaossbutton_initGraphics, below */
void scenesetaossbutton_procInit(void);
void target_022319b4(void); /* scenesetaossbutton_procInit2, below */
void scenesetaossbutton_procScene(void);
void scenesetaossbutton_input(void);
void scenesetaossbutton_draw(void);
void scenesetaossbutton_button(void);
void scenesetaossbutton_endScene(void);
void target_02231bf8(void); /* scenesetaossbutton_endScene2, below */
void scenesetaossbutton_taskVBlank(void);
void target_02231df4(void); /* scenesetaosscomplete_initGraphics, below */
void scenesetaosscomplete_procInit(void);
void scenesetaplist_initGraphics(void);
void scenesetaplist_initScrollBar(void);
void scenesetaplist_initObj(void);
void scenesetaplist_procInit(void);
void scenesetaplist_drawApInfo(void);
void scenesetaplist_taskVBlank(void);
void scenesetaplist_dispFocus(void);

/* ---- Waiting for the other console (sceneoptmovwait.c) ---- */

/* Ends the wireless part if the player cancelled. */
void DWCUtilPageMulti5_DisableButtons(void) {
    if (gDwcUtilMoveWaitResult == DWC_UTIL_MOVE_WAIT_CANCELLED) {
        DWCi_MOVlEnd();
    }
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02231628); /* DWCUtilPageMulti5_FadeOut */
}

/* Fades the page out, with the upper screen if the player cancelled. */
void DWCUtilPageMulti5_FadeOut(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if ((gDwcUtilMoveWaitResult == DWC_UTIL_MOVE_WAIT_CANCELLED) && !DWCi_MOVlIsEnd()) {
        return;
    }
    DWCi_BTNlEnd();
    if (gDwcUtilMoveWaitResult == DWC_UTIL_MOVE_WAIT_CANCELLED) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(DWCUtilPageMulti5_WaitFadeOut);
}

/* Called when another console has downloaded the program
 * (DWC_UTIL_MOVE_ENTERED), or when something went wrong. */
void DWCUtilPageMulti5_OnMoveEvent(int event) {
    DWCi_SNDlStop();
    if (event == DWC_UTIL_MOVE_ENTERED) {
        gDwcUtilMoveWaitResult = DWC_UTIL_MOVE_WAIT_ENTERED;
        DWCi_SNDlPlay(DWC_UTIL_SOUND_SUCCESS);
    } else {
        gDwcUtilMoveWaitResult = DWC_UTIL_MOVE_WAIT_FAILED;
        DWCi_SNDlPlay(DWC_UTIL_SOUND_FAILURE);
    }
    DWCi_MOVlChangeCallback(NULL);
    DWCi_ChangeScene(target_022315f0); /* DWCUtilPageMulti5_DisableButtons */
}

/* ---- AOSS: press the button of the access point (scenesetaossbutton.c) ---- */

/* Is the lid closed? */
s32 scenesetaossbutton_isFold(void) {
    if (DWC_UTIL_LID_CLOSED) {
        return 1;
    }
    return 0;
}

/* Tells the player to press the button of the access point. */
void DWCi_SceneSetAossButton(void) {
    gDwcUtilAossPage.frames = 0;
    target_0223187c(); /* scenesetaossbutton_initGraphics */
    DWCi_HLlLoadSet();
    /* "Connect to an AOSS-compatible access point." */
    DWCi_COMMENTlDispEx(54, -1, 0);
    DWCi_CMNlStep(2);
    /* "Confirm that you are using an AOSS-compatible access point. Then, press the ..." */
    DWCi_CMNlMsgDraw(34);
    DWCi_ANIMElInitEx(0);
    DWCi_AOSSlInit();
    DWCi_SNDlPlay(DWC_UTIL_SOUND_WAITING);
    DWCi_ChangeScene(scenesetaossbutton_procInit);
}

/* Loads the background of the page. */
void scenesetaossbutton_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jbBgStep3_ncg_l_02251284, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_ybBgStep3_ncl_l_0225129c, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_022512b4, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void scenesetaossbutton_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(target_022319b4); /* scenesetaossbutton_procInit2 */
}

/* Once the button is in place, runs the page in the vertical blank: the AOSS
 * library takes the main loop. */
void scenesetaossbutton_procInit2(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_HIDDEN) {
        return;
    }
    gDwcUtilAossPage.vblankTask = DWCi_TSKlForm(DWC_UTIL_TASKS_VBLANK, scenesetaossbutton_taskVBlank, NULL,
                                                DWC_UTIL_TASK_PRIORITY);
    DWCi_ChangeScene(scenesetaossbutton_procScene);
}

/* Fades the page out, with the upper screen if the setup did not work. */
void scenesetaossbutton_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    DWCi_BTNlEnd();
    if (gDwcUtilAossPage.done == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02231bf8); /* scenesetaossbutton_endScene2 */
}

/* Once it is faded out: ends the setup, saving what it received, and shows
 * the success, or goes back to the ways to connect. */
void scenesetaossbutton_endScene2(void) {
    s32 save;

    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if (gDwcUtilAossPage.done == 0 && DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    if (gDwcUtilAossPage.done != 0) {
        save = 1;
    } else {
        save = 0;
    }
    DWCi_AOSSlEnd(save);
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    if (gDwcUtilAossPage.done == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    }
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilAossPage.done == 0) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(target_02231db8); /* DWCi_SceneSetAossComplete */
}

/* The setup failed: keeps the page until 1080 frames have passed in all, so
 * that it does not end too soon, then leaves it. */
void scenesetaossbutton_procWait(void) {
    scenesetaossbutton_input();
    scenesetaossbutton_draw();
    scenesetaossbutton_button();
    gDwcUtilAossPage.frames = (u16) (gDwcUtilAossPage.frames + 1);
    if ((u32)gDwcUtilAossPage.frames < 0x438U) {
        return;
    }
    DWCi_SNDlStop();
    DWCi_ChangeScene(scenesetaossbutton_endScene);
}

/* The player cancelled: leaves the page. */
void scenesetaossbutton_procCancel(void) {
    DWCi_SNDlStop();
    DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
    gDwcUtilAossPage.done = 0;
    DWCi_ChangeScene(scenesetaossbutton_endScene);
}

/* ---- "AOSS setup is complete" (scenesetaosscomplete.c) ---- */

/* Tells that the setup worked. */
void DWCi_SceneSetAossComplete(void) {
    gDwcUtilAossDoneFrames = 0;
    target_02231df4(); /* scenesetaosscomplete_initGraphics */
    DWCi_HLlLoadSet();
    /* "AOSS setup is complete." */
    DWCi_CMNlMsgDraw(35);
    DWCi_SNDlPlay(DWC_UTIL_SOUND_SUCCESS);
    DWCi_ChangeScene(scenesetaosscomplete_procInit);
}

/* Loads the background of the page. */
void scenesetaosscomplete_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_022512c8, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* ---- The access points found (scenesetaplist.c) ---- */

/* Shows the access points the search found. Coming back from the key entry
 * (value 2 of the scene), the list is where it was. */
void DWCi_SceneSetApList(void) {
    s32 comingBack;

    gDwcUtilApListPage.list = DWCi_HEAPlAllocEx(0x5C, 4);
    DWCi_GetParam2_(&comingBack, NULL);
    if (comingBack == 0) {
        gDwcUtilApListPage.focus = 0;
        gDwcUtilApListPage.scroll = 0;
    }
    gDwcUtilApListPage.list->count = DWCi_SEARCHlGetApInfo(&gDwcUtilApListPage.list->entries);
    scenesetaplist_initGraphics();
    DWCi_HLlLoadSet();
    /* "Tap the access point you want to connect to." */
    DWCi_COMMENTlDispEx(52, -1, 0);
    DWCi_CMNlStep(2);
    scenesetaplist_initScrollBar();
    scenesetaplist_initObj();
    gDwcUtilApListPage.list->text = DWCi_FNTlFormBgEx(DWC_UTIL_MAIN, 0);
    gDwcUtilApListPage.list->vblankTask = DWCi_TSKlForm(DWC_UTIL_TASKS_VBLANK, scenesetaplist_taskVBlank, NULL,
                                                        110);
    scenesetaplist_drawApInfo();
    scenesetaplist_dispFocus();
    DWCi_ChangeScene(scenesetaplist_procInit);
}
