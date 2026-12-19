/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetrakubutton1_procError ov030_022382a4_usa_call
#define scenesetrakubutton1_procError1 ov030_022382d0_usa_call
#define scenesetrakucomplete_procInit ov030_022383ac_usa_call
#define DWCUtilTestDone_WaitFadeIn ov030_022383e0_usa_call
#define DWCUtilTestDone_Main ov030_02238404_usa_call
#define scenesetrakucomplete_draw ov030_02238414_usa_call
#define scenesetrakucomplete_endScene ov030_02238418_usa_call
#define scenesetrakucomplete_endScene1 ov030_02238454_usa_call
#define scenesetrakuready_procInit ov030_0223861c_usa_call
#define scenesetrakuready_procInit2 ov030_022386b0_usa_call
#define scenesetrakuready_procScene ov030_022386d8_usa_call
#define scenesetrakuready_input ov030_022386f8_usa_call
#define scenesetrakuready_draw ov030_02238730_usa_call
#define scenesetrakuready_button ov030_02238734_usa_call
#define scenesetrakuready_endScene ov030_02238760_usa_call
#define scenesetrakuready_procError ov030_02238940_usa_call
#define scenesetrakuready_procError1 ov030_0223896c_usa_call
#define scenesetsearch_procInit ov030_02238a9c_usa_call
#define scenesetsearch_procInit2 ov030_02238b2c_usa_call
#define DWCUtilApSearch_Main ov030_02238b54_usa_call
#define DWCUtilApSearch_HandleInput ov030_02238c94_usa_call
#define scenesetsearch_draw ov030_02238cb8_usa_call
#define DWCUtilApSearch_HandleChoice ov030_02238cbc_usa_call
#define DWCUtilApSearch_DisableButtons ov030_02238ce8_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlVisible target_022434d0
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_BTNlGet target_02229794
#define DWCi_EFFlCheck target_022429bc
#define DWCi_BTNlSet target_022297a8
#define DWCi_SNDlStop target_0223d248
#define OS_Sleep target_020936b0
#define scenesetrakubutton1_endScene target_0223808c
#define scenesetrakucomplete_wait target_022384c4
#define scenesetrakuready_isFold target_022384f8
#define scenesetrakuready_procInit1 target_02238670
#define scenesetrakuready_endScene1 target_02238780
#define scenesetrakuready_checkRaku target_022388bc
#define scenesetsearch_procInit1 target_02238af0
#define DWCUtilApSearch_CheckScan target_02238b6c
#define scenesetsearch_endScene1 target_02238d08
#define DWCi_WINlGet target_0223e804
#define DWCi_WINlEnd target_0223e7c0
#define DWCi_WINlIsInit target_0223e818
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlEnable target_02229808
#define DWCi_IPTlCheckTrigger target_02243cbc
#define DWCi_BTNlDisable target_02229820
#define DWCi_EFFlWait target_02242be0
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SetParam_ target_0222de38
#define DWCi_SetParam2_ target_0222de74
#define DWCi_SceneSetTestConfirm target_0223aa28
/* NAMES END */
#include "wwdiy/dwc_util.h"

void OS_Sleep(int milliseconds);
void scenesetrakubutton1_endScene(void);
void target_022382d0(void); /* scenesetrakubutton1_procError1, below */
void target_022383e0(void); /* DWCUtilTestDone_WaitFadeIn, below */
void target_02238404(void); /* DWCUtilTestDone_Main, below */
void target_02238414(void); /* scenesetrakucomplete_draw, below */
void target_02238454(void); /* scenesetrakucomplete_endScene1, below */
void scenesetrakucomplete_wait(void);
int scenesetrakuready_isFold(void);
void scenesetrakuready_procInit1(void);
void target_022386d8(void); /* scenesetrakuready_procScene, below */
void target_022386f8(void); /* scenesetrakuready_input, below */
void target_02238730(void); /* scenesetrakuready_draw, below */
void target_02238734(void); /* scenesetrakuready_button, below */
void target_02238760(void); /* scenesetrakuready_endScene, below */
void scenesetrakuready_endScene1(void);
void scenesetrakuready_checkRaku(void);
void target_0223896c(void); /* scenesetrakuready_procError1, below */
void scenesetsearch_procInit1(void);
void target_02238b54(void); /* DWCUtilApSearch_Main, below */
void DWCUtilApSearch_CheckScan(void);
void target_02238c94(void); /* DWCUtilApSearch_HandleInput, below */
void target_02238cb8(void); /* scenesetsearch_draw, below */
void target_02238cbc(void); /* DWCUtilApSearch_HandleChoice, below */
void target_02238ce8(void); /* DWCUtilApSearch_DisableButtons, below */
void scenesetsearch_endScene1(void);

/* ---- Rakuraku, step 3 (scenesetrakubutton1.c) ---- */

/* Closes the message window at the press of its button. */
void scenesetrakubutton1_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(target_022382d0); /* scenesetrakubutton1_procError1 */
    }
}

/* Once the message window is gone, goes on. */
void scenesetrakubutton1_procError1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetrakubutton1_endScene);
    }
}

/* ---- Rakuraku worked (scenesetrakucomplete.c) ---- */

/* Fades the page in. */
void scenesetrakucomplete_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(target_022383e0); /* DWCUtilTestDone_WaitFadeIn */
}

/* Waits for the page to fade in. */
void DWCUtilTestDone_WaitFadeIn(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_ChangeScene(target_02238404); /* DWCUtilTestDone_Main */
    }
}

/* One frame of the page. */
void DWCUtilTestDone_Main(void) {
    scenesetrakucomplete_wait();
    target_02238414(); /* scenesetrakucomplete_draw */
}

/* Nothing on this page moves. */
void scenesetrakucomplete_draw(void) {
}

/* A button was pressed: lets it be seen. */
void scenesetrakucomplete_endScene(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02238454); /* scenesetrakucomplete_endScene1 */
}

/* Once it is faded out, goes on to the connection test. */
void scenesetrakucomplete_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
        DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
        DWCi_SetParam_(0, 0);
        DWCi_SetParam2_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetTestConfirm);
    }
}

/* ---- Rakuraku, step 1 (scenesetrakuready.c) ---- */

/* Fades the page in. */
void scenesetrakuready_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(scenesetrakuready_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetrakuready_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_022386d8); /* scenesetrakuready_procScene */
    }
}

/* One frame of the page; checks the setup as well. */
void scenesetrakuready_procScene(void) {
    OS_Sleep(10);
    scenesetrakuready_checkRaku();
    target_022386f8(); /* scenesetrakuready_input */
    target_02238730(); /* scenesetrakuready_draw */
    target_02238734(); /* scenesetrakuready_button */
}

/* B or a closed lid presses "cancel". */
void scenesetrakuready_input(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
        return;
    }
    if (scenesetrakuready_isFold()) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void scenesetrakuready_draw(void) {
}

/* At the press of "cancel", leaves the page. */
void scenesetrakuready_button(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
        DWCi_ChangeScene(target_02238760); /* scenesetrakuready_endScene */
    }
}

/* A button was pressed: lets it be seen. */
void scenesetrakuready_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetrakuready_endScene1);
}

/* Closes the message window at the press of its button. */
void scenesetrakuready_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(target_0223896c); /* scenesetrakuready_procError1 */
    }
}

/* Once the message window is gone, goes on. */
void scenesetrakuready_procError1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(target_02238760); /* scenesetrakuready_endScene */
    }
}

/* ---- "Searching for an access point..." (scenesetsearch.c) ---- */

/* Fades the page in. */
void scenesetsearch_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(scenesetsearch_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetsearch_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_02238b54); /* DWCUtilApSearch_Main */
    }
}

/* One frame of the page. */
void DWCUtilApSearch_Main(void) {
    target_02238c94(); /* DWCUtilApSearch_HandleInput */
    target_02238cb8(); /* scenesetsearch_draw */
    target_02238cbc(); /* DWCUtilApSearch_HandleChoice */
    DWCUtilApSearch_CheckScan();
}

/* B presses the button. */
void DWCUtilApSearch_HandleInput(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_SNDlStop();
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void scenesetsearch_draw(void) {
}

/* At the press of "cancel", stops searching. */
void DWCUtilApSearch_HandleChoice(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
        DWCi_ChangeScene(target_02238ce8); /* DWCUtilApSearch_DisableButtons */
    }
}

/* A button was pressed: lets it be seen. */
void DWCUtilApSearch_DisableButtons(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetsearch_endScene1);
}
