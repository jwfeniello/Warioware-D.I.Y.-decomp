#include "wwdiy/dwc_util.h"

void DWCUtilApSearch_DisableButtons(void);
void scenesetsearch_endScene2(void);
void target_02238e50(void); /* scenesetsearch_procError1, below */
void scenesetselectap_procInit1(void);
void target_022391ac(void); /* scenesetselectap_procScene, below */
void scenesetselectap_input(void);
void target_022392b4(void); /* scenesetselectap_draw, below */
void scenesetselectap_button(void);
void scenesetselectway_procInit1(void);
void target_02239e78(void); /* scenesetselectway_procScene, below */
void scenesetselectway_input(void);
void target_0223a010(void); /* scenesetselectway_draw, below */
void scenesetselectway_button(void);
void scenesetselectway_endScene1(void);
void target_0223a5dc(void); /* scenesettest_procScene, below */
void target_0223a5f0(void); /* scenesettest_input, below */
void target_0223a5f4(void); /* scenesettest_draw, below */
void target_0223a5f8(void); /* scenesettest_button, below */
void target_0223a624(void); /* scenesettest_endScene1, below */
void scenesettest_endScene2(void);
void target_0223a884(void); /* scenesettestcomp_procInit1, below */
void target_0223a8a8(void); /* scenesettestcomp_procScene, below */
void target_0223a8b8(void); /* scenesettestcomp_draw, below */
void scenesettestcomp_wait(void);

/* ---- "Searching for an access point..." (scenesetsearch.c) ---- */

/* Fades the page out. */
void scenesetsearch_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_BTNlEnd();
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
        DWCi_ChangeScene(scenesetsearch_endScene2);
    }
}

/* Closes the message window at the press of its button. */
void scenesetsearch_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(target_02238e50); /* scenesetsearch_procError1 */
    }
}

/* Once the message window is gone, goes on. */
void scenesetsearch_procError1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(DWCUtilApSearch_DisableButtons);
    }
}

/* ---- The three connections (scenesetselectap.c) ---- */

/* Fades the page in. */
void scenesetselectap_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
    DWCi_ChangeScene(scenesetselectap_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetselectap_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN && DWCi_STEPlGet() != 1) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_022391ac); /* scenesetselectap_procScene */
    }
}

/* One frame of the page. */
void scenesetselectap_procScene(void) {
    scenesetselectap_input();
    target_022392b4(); /* scenesetselectap_draw */
    scenesetselectap_button();
}

/* Nothing on this page moves. */
void scenesetselectap_draw(void) {
}

/* Once the message window is gone, back to the page. */
void scenesetselectap_procErase1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_022391ac); /* scenesetselectap_procScene */
    }
}

/* ---- The ways to set up a connection (scenesetselectway.c) ---- */

/* Fades the page in. */
void scenesetselectway_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
    DWCi_ChangeScene(scenesetselectway_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetselectway_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_02239e78); /* scenesetselectway_procScene */
    }
}

/* One frame of the page. */
void scenesetselectway_procScene(void) {
    scenesetselectway_input();
    target_0223a010(); /* scenesetselectway_draw */
    scenesetselectway_button();
}

/* Nothing on this page moves. */
void scenesetselectway_draw(void) {
}

/* A button was pressed: lets it be seen. */
void scenesetselectway_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetselectway_endScene1);
}

/* ---- "Testing connection..." (scenesettest.c) ---- */

/* Waits for the page to fade in. */
void scenesettest_procInit1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_ChangeScene(target_0223a5dc); /* scenesettest_procScene */
    }
}

/* One frame of the page. */
void scenesettest_procScene(void) {
    target_0223a5f0(); /* scenesettest_input */
    target_0223a5f4(); /* scenesettest_draw */
    target_0223a5f8(); /* scenesettest_button */
}

/* There is nothing to press during the test. */
void scenesettest_input(void) {
}

/* Nothing on this page moves. */
void scenesettest_draw(void) {
}

/* There is no button. */
void scenesettest_button(void) {
}

/* The test is over: fades the page out. */
void DWCUtilAutoConnect_FadeOut(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0223a624); /* scenesettest_endScene1 */
}

/* Fades the page out. */
void scenesettest_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_ChangeScene(scenesettest_endScene2);
    }
}

/* ---- "Connection successful." (scenesettestcomp.c) ---- */

/* Fades the page in. */
void scenesettestcomp_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(target_0223a884); /* scenesettestcomp_procInit1 */
}

/* Waits for the page to fade in. */
void scenesettestcomp_procInit1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_ChangeScene(target_0223a8a8); /* scenesettestcomp_procScene */
    }
}

/* One frame of the page. */
void scenesettestcomp_procScene(void) {
    scenesettestcomp_wait();
    target_0223a8b8(); /* scenesettestcomp_draw */
}

/* Nothing on this page moves. */
void scenesettestcomp_draw(void) {
}
