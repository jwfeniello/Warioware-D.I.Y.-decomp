#include "wwdiy/dwc_util.h"
#include "wwdiy/decls/main_lib_nitro.h"

void DWCUtilAddressSettings_Main(void);
void scenesetlistsave_initGraphics(void);
void target_0223791c(void); /* scenesetlistsave_procInit, below */
void scenesetlistsave_procInit1(void);
void target_022379e8(void); /* scenesetlistsave_input, below */
void target_022379ec(void); /* scenesetlistsave_draw, below */
void target_022379f0(void); /* DWCUtilSaveSettings_FadeOut, below */
void target_02237a2c(void); /* scenesetlistsave_endScene1, below */
int scenesetrakubutton_isFold(void);
void scenesetrakubutton_procInit1(void);
void target_02237bec(void); /* scenesetrakubutton_procScene, below */
void target_02237c0c(void); /* DWCUtilTestProgress_HandleInput, below */
void target_02237c44(void); /* scenesetrakubutton_draw, below */
void target_02237c48(void); /* scenesetrakubutton_button, below */
void target_02237c74(void); /* DWCUtilTestProgress_DisableButtons, below */
void DWCUtilTestProgress_FadeOut(void);
void DWCUtilTestProgress_PollTest(void);
void target_02237e80(void); /* DWCUtilTestProgress_WaitDialogClosed, below */
int scenesetrakubutton1_isFold(void);
void scenesetrakubutton1_procInit1(void);
void target_02238004(void); /* scenesetrakubutton1_procScene, below */
void target_02238024(void); /* DWCUtilTestConnect_HandleInput, below */
void target_0223805c(void); /* scenesetrakubutton1_draw, below */
void target_02238060(void); /* scenesetrakubutton1_button, below */
void target_0223808c(void); /* scenesetrakubutton1_endScene, below */
void scenesetrakubutton1_endScene1(void);
void scenesetrakubutton1_checkRaku(void);

/* ---- The list of settings (scenesetlist.c) ---- */

/* Once the message window is gone, back to the list. */
void scenesetlist_procError1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(DWCUtilAddressSettings_Main);
    }
}

/* ---- Saving the settings (scenesetlistsave.c) ---- */

/* Saves the settings and says so. */
void DWCi_SceneSetListSave(void) {
    scenesetlistsave_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_SETTINGlSet();
    DWCi_ChangeScene(target_0223791c); /* scenesetlistsave_procInit */
}

/* Fades the page in. */
void scenesetlistsave_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
    DWCi_ChangeScene(scenesetlistsave_procInit1);
}

/* Waits for the button of the message window. */
void scenesetlistsave_procScene(void) {
    target_022379e8(); /* scenesetlistsave_input */
    target_022379ec(); /* scenesetlistsave_draw */
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(target_022379f0); /* DWCUtilSaveSettings_FadeOut */
    }
}

/* The message window handles the keys. */
void scenesetlistsave_input(void) {
}

/* Nothing on this page moves. */
void scenesetlistsave_draw(void) {
}

/* Fades the page out. */
void DWCUtilSaveSettings_FadeOut(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02237a2c); /* scenesetlistsave_endScene1 */
}

/* Once the message window is gone and the page is faded out, goes back to
 * the connections. */
void scenesetlistsave_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
        DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectAp);
    }
}

/* ---- Rakuraku, step 2 (scenesetrakubutton.c) ---- */

/* Fades the page in. */
void scenesetrakubutton_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(scenesetrakubutton_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetrakubutton_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_02237bec); /* scenesetrakubutton_procScene */
    }
}

/* One frame of the page; checks the setup as well. */
void scenesetrakubutton_procScene(void) {
    OS_Sleep(10);
    DWCUtilTestProgress_PollTest();
    target_02237c0c(); /* DWCUtilTestProgress_HandleInput */
    target_02237c44(); /* scenesetrakubutton_draw */
    target_02237c48(); /* scenesetrakubutton_button */
}

/* B or a closed lid presses "cancel". */
void DWCUtilTestProgress_HandleInput(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
        return;
    }
    if (scenesetrakubutton_isFold()) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void scenesetrakubutton_draw(void) {
}

/* At the press of "cancel", leaves the page. */
void scenesetrakubutton_button(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
        DWCi_ChangeScene(target_02237c74); /* DWCUtilTestProgress_DisableButtons */
    }
}

/* A button was pressed: lets it be seen. */
void DWCUtilTestProgress_DisableButtons(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(DWCUtilTestProgress_FadeOut);
}

/* The time is over: closes the message window at the press of its button. */
void DWCUtilTestProgress_WaitDialog(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(target_02237e80); /* DWCUtilTestProgress_WaitDialogClosed */
    }
}

/* Once the message window is gone, leaves the page. */
void DWCUtilTestProgress_WaitDialogClosed(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(target_02237c74); /* DWCUtilTestProgress_DisableButtons */
    }
}

/* ---- Rakuraku, step 3 (scenesetrakubutton1.c) ---- */

/* Fades the page in. */
void scenesetrakubutton1_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(scenesetrakubutton1_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetrakubutton1_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_02238004); /* scenesetrakubutton1_procScene */
    }
}

/* One frame of the page; checks the setup as well. */
void scenesetrakubutton1_procScene(void) {
    OS_Sleep(10);
    scenesetrakubutton1_checkRaku();
    target_02238024(); /* DWCUtilTestConnect_HandleInput */
    target_0223805c(); /* scenesetrakubutton1_draw */
    target_02238060(); /* scenesetrakubutton1_button */
}

/* B or a closed lid presses "cancel". */
void DWCUtilTestConnect_HandleInput(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
        return;
    }
    if (scenesetrakubutton1_isFold()) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void scenesetrakubutton1_draw(void) {
}

/* At the press of "cancel", leaves the page. */
void scenesetrakubutton1_button(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
        DWCi_ChangeScene(target_0223808c); /* scenesetrakubutton1_endScene */
    }
}

/* A button was pressed: lets it be seen. */
void scenesetrakubutton1_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetrakubutton1_endScene1);
}
