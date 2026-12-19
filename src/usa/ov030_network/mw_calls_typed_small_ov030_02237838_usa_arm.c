/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetlist_procError1 ov030_02237838_usa_call
#define DWCi_SceneSetListSave ov030_02237868_usa_call
#define scenesetlistsave_procInit ov030_0223791c_usa_call
#define scenesetlistsave_procScene ov030_022379c0_usa_call
#define scenesetlistsave_input ov030_022379e8_usa_call
#define scenesetlistsave_draw ov030_022379ec_usa_call
#define DWCUtilSaveSettings_FadeOut ov030_022379f0_usa_call
#define scenesetlistsave_endScene1 ov030_02237a2c_usa_call
#define scenesetrakubutton_procInit ov030_02237b64_usa_call
#define scenesetrakubutton_procInit2 ov030_02237bc4_usa_call
#define scenesetrakubutton_procScene ov030_02237bec_usa_call
#define DWCUtilTestProgress_HandleInput ov030_02237c0c_usa_call
#define scenesetrakubutton_draw ov030_02237c44_usa_call
#define scenesetrakubutton_button ov030_02237c48_usa_call
#define DWCUtilTestProgress_DisableButtons ov030_02237c74_usa_call
#define DWCUtilTestProgress_WaitDialog ov030_02237e54_usa_call
#define DWCUtilTestProgress_WaitDialogClosed ov030_02237e80_usa_call
#define scenesetrakubutton1_procInit ov030_02237f7c_usa_call
#define scenesetrakubutton1_procInit2 ov030_02237fdc_usa_call
#define scenesetrakubutton1_procScene ov030_02238004_usa_call
#define DWCUtilTestConnect_HandleInput ov030_02238024_usa_call
#define scenesetrakubutton1_draw ov030_0223805c_usa_call
#define scenesetrakubutton1_button ov030_02238060_usa_call
#define scenesetrakubutton1_endScene ov030_0223808c_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlSet target_022297a8
#define OS_Sleep target_020936b0
#define DWCi_WINlIsInit target_0223e818
#define DWCi_SNDlPlay target_0223d1e0
#define DWCUtilAddressSettings_Main target_02235860
#define scenesetlistsave_initGraphics target_02237888
#define scenesetlistsave_procInit1 target_02237970
#define scenesetrakubutton_isFold target_02237a88
#define scenesetrakubutton_procInit1 target_02237b98
#define DWCUtilTestProgress_FadeOut target_02237c94
#define DWCUtilTestProgress_PollTest target_02237dd0
#define scenesetrakubutton1_isFold target_02237ea0
#define scenesetrakubutton1_procInit1 target_02237fb0
#define scenesetrakubutton1_endScene1 target_022380ac
#define scenesetrakubutton1_checkRaku target_022381cc
#define DWCi_EFFlCheck target_022429bc
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlEnable target_02229808
#define DWCi_IPTlCheckTrigger target_02243cbc
#define DWCi_SNDlStop target_0223d248
#define DWCi_BTNlDisable target_02229820
#define DWCi_EFFlWait target_02242be0
#define DWCi_HLlLoadSet target_0222a37c
#define DWCi_SETTINGlSet target_0223cadc
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SetParam_ target_0222de38
#define DWCi_SceneSetSelectAp target_02238e70
#define DWCi_WINlGet target_0223e804
#define DWCi_WINlEnd target_0223e7c0
/* NAMES END */
#include "wwdiy/dwc_util.h"

void OS_Sleep(int milliseconds);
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
