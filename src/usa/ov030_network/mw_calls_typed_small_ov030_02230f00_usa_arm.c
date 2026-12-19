/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneoptmovfailure_endScene ov030_02230f00_usa_call
#define sceneoptmovuser_procInit ov030_0223117c_usa_call
#define sceneoptmovuser_procInit1 ov030_022311b0_usa_call
#define sceneoptmovuser_procInit2 ov030_022311d4_usa_call
#define sceneoptmovuser_input ov030_02231268_usa_call
#define sceneoptmovuser_draw ov030_0223126c_usa_call
#define sceneoptmovuser_cbMov ov030_022313f0_usa
#define sceneoptmovwait_procInit ov030_022314f0_usa_call
#define DWCUtilPageMulti5_WaitButtons ov030_02231550_usa_call
#define sceneoptmovwait_procScene ov030_02231574_usa_call
#define DWCUtilPageMulti5_HandleInput ov030_02231588_usa_call
#define sceneoptmovwait_draw ov030_022315c0_usa_call
#define DWCUtilPageMulti5_HandleChoice ov030_022315c4_usa_call
#define scenesetaossbutton_procInit ov030_02231924_usa_call
#define scenesetaossbutton_input ov030_02231ad0_usa_call
#define scenesetaossbutton_draw ov030_02231b08_usa_call
#define scenesetaossbutton_taskVBlank ov030_02231cd4_usa_call
#define scenesetaossbutton_procError ov030_02231cf0_usa_call
#define scenesetaossbutton_procError1 ov030_02231d1c_usa_call
#define scenesetaosscomplete_procInit ov030_02231e60_usa_call
#define DWCUtilPageMulti4_WaitFadeIn ov030_02231e94_usa_call
#define scenesetaosscomplete_procScene ov030_02231eb8_usa_call
#define scenesetaosscomplete_draw ov030_02231ec8_usa_call
#define DWCUtilPageMulti4_FadeOut ov030_02231ecc_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlSet target_022297a8
#define sceneoptmovfailure_endScene1 target_02230f20
#define sceneoptmovuser_procScene target_022311f8
#define sceneoptmovwait_isFold target_02231404
#define sceneoptmovwait_procInit1 target_02231524
#define DWCUtilPageMulti5_DisableButtons target_022315f0
#define scenesetaossbutton_isFold target_022317fc
#define scenesetaossbutton_procInit1 target_02231978
#define scenesetaossbutton_button target_02231b0c
#define scenesetaossbutton_endScene target_02231b58
#define DWCUtilPageMulti4_WaitFadeOut target_02231f08
#define scenesetaosscomplete_wait target_02231f78
#define DWCi_EFFlCheck target_022429bc
#define DWCi_WINlGet target_0223e804
#define DWCi_BTNlGet target_02229794
#define DWCi_IPTlCheckTrigger target_02243cbc
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_BTNlDisable target_02229820
#define DWCi_EFFlWait target_02242be0
#define gDwcUtilMoveUserPage target_02255724
#define DWCi_SNDlStop target_0223d248
#define DWCi_IPTlRead target_02243a0c
#define DWCi_TSKlAct target_02244ad0
#define DWCi_WINlEnd target_0223e7c0
#define DWCi_WINlIsInit target_0223e818
/* NAMES END */
#include "wwdiy/dwc_util.h"

void sceneoptmovfailure_endScene1(void);
void target_022311b0(void); /* sceneoptmovuser_procInit1, below */
void target_022311d4(void); /* sceneoptmovuser_procInit2, below */
void sceneoptmovuser_procScene(void);
int sceneoptmovwait_isFold(void);
void sceneoptmovwait_procInit1(void);
void target_02231574(void); /* sceneoptmovwait_procScene, below */
void target_02231588(void); /* DWCUtilPageMulti5_HandleInput, below */
void target_022315c0(void); /* sceneoptmovwait_draw, below */
void target_022315c4(void); /* DWCUtilPageMulti5_HandleChoice, below */
void DWCUtilPageMulti5_DisableButtons(void);
int scenesetaossbutton_isFold(void);
void scenesetaossbutton_procInit1(void);
void target_02231ad0(void); /* scenesetaossbutton_input, below */
void scenesetaossbutton_button(void);
void scenesetaossbutton_endScene(void);
void target_02231d1c(void); /* scenesetaossbutton_procError1, below */
void target_02231e94(void); /* DWCUtilPageMulti4_WaitFadeIn, below */
void target_02231eb8(void); /* scenesetaosscomplete_procScene, below */
void target_02231ec8(void); /* scenesetaosscomplete_draw, below */
void DWCUtilPageMulti4_WaitFadeOut(void);
void scenesetaosscomplete_wait(void);

/* ---- The transfer failed: again? (sceneoptmovfailure.c) ---- */

/* A button was pressed: lets it be seen. */
void sceneoptmovfailure_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(sceneoptmovfailure_endScene1);
}

/* ---- "Transfer Nintendo WFC configuration?" (sceneoptmovuser.c) ---- */

/* Fades the page in. */
void sceneoptmovuser_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(target_022311b0); /* sceneoptmovuser_procInit1 */
}

/* Waits for the page to fade in. */
void sceneoptmovuser_procInit1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_ChangeScene(target_022311d4); /* sceneoptmovuser_procInit2 */
    }
}

/* Waits for the message window to open. */
void sceneoptmovuser_procInit2(void) {
    if (DWCi_WINlGet() != DWC_UTIL_WINDOW_HIDDEN) {
        DWCi_ChangeScene(sceneoptmovuser_procScene);
    }
}

/* The message window handles the keys. */
void sceneoptmovuser_input(void) {
}

/* Nothing on this page moves. */
void sceneoptmovuser_draw(void) {
}

/* Called when the move ends while the player is being asked. */
void sceneoptmovuser_cbMov(void) {
    gDwcUtilMoveUserPage.ended = 1;
}

/* ---- Waiting for the other console (sceneoptmovwait.c) ---- */

/* Fades the page in. */
void sceneoptmovwait_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(sceneoptmovwait_procInit1);
}

/* Waits for the button to come in. */
void DWCUtilPageMulti5_WaitButtons(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_ChangeScene(target_02231574); /* sceneoptmovwait_procScene */
    }
}

/* One frame of the page. */
void sceneoptmovwait_procScene(void) {
    target_02231588(); /* DWCUtilPageMulti5_HandleInput */
    target_022315c0(); /* sceneoptmovwait_draw */
    target_022315c4(); /* DWCUtilPageMulti5_HandleChoice */
}

/* B or a closed lid presses "cancel". */
void DWCUtilPageMulti5_HandleInput(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
        return;
    }
    if (sceneoptmovwait_isFold()) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void sceneoptmovwait_draw(void) {
}

/* At the press of "cancel", stops waiting. */
void DWCUtilPageMulti5_HandleChoice(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
        DWCi_ChangeScene(DWCUtilPageMulti5_DisableButtons);
    }
}

/* ---- AOSS: press the button of the access point (scenesetaossbutton.c) ---- */

/* Fades the page in. */
void scenesetaossbutton_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(scenesetaossbutton_procInit1);
}

/* B or a closed lid presses "cancel". */
void scenesetaossbutton_input(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
        return;
    }
    if (scenesetaossbutton_isFold()) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void scenesetaossbutton_draw(void) {
}

/* Task of the vertical blank: keeps the page alive while the AOSS library,
 * which does not return for long, runs in the main loop. */
void scenesetaossbutton_taskVBlank(void) {
    DWCi_IPTlRead();
    DWCi_TSKlAct(DWC_UTIL_TASKS_FRAME);
    target_02231ad0(); /* scenesetaossbutton_input */
    scenesetaossbutton_button();
}

/* Closes the message window at the press of its button. */
void scenesetaossbutton_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(target_02231d1c); /* scenesetaossbutton_procError1 */
    }
}

/* Once the message window is gone, leaves the page. */
void scenesetaossbutton_procError1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetaossbutton_endScene);
    }
}

/* ---- "AOSS setup is complete" (scenesetaosscomplete.c) ---- */

/* Fades the page in. */
void scenesetaosscomplete_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(target_02231e94); /* DWCUtilPageMulti4_WaitFadeIn */
}

/* Waits for the page to fade in. */
void DWCUtilPageMulti4_WaitFadeIn(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_ChangeScene(target_02231eb8); /* scenesetaosscomplete_procScene */
    }
}

/* One frame of the page. */
void scenesetaosscomplete_procScene(void) {
    scenesetaosscomplete_wait();
    target_02231ec8(); /* scenesetaosscomplete_draw */
}

/* Nothing on this page moves. */
void scenesetaosscomplete_draw(void) {
}

/* Fades the page out. */
void DWCUtilPageMulti4_FadeOut(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(DWCUtilPageMulti4_WaitFadeOut);
}
