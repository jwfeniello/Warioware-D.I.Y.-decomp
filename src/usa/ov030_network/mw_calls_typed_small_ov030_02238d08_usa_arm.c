/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetsearch_endScene1 ov030_02238d08_usa_call
#define scenesetsearch_procError ov030_02238e24_usa_call
#define scenesetsearch_procError1 ov030_02238e50_usa_call
#define scenesetselectap_procInit ov030_022390e8_usa_call
#define scenesetselectap_procInit2 ov030_02239178_usa_call
#define scenesetselectap_procScene ov030_022391ac_usa_call
#define scenesetselectap_draw ov030_022392b4_usa_call
#define scenesetselectap_procErase1 ov030_02239abc_usa_call
#define scenesetselectway_procInit ov030_02239dc0_usa_call
#define scenesetselectway_procInit2 ov030_02239e50_usa_call
#define scenesetselectway_procScene ov030_02239e78_usa_call
#define scenesetselectway_draw ov030_0223a010_usa_call
#define scenesetselectway_endScene ov030_0223a068_usa_call
#define scenesettest_procInit1 ov030_0223a5a8_usa_call
#define scenesettest_procScene ov030_0223a5dc_usa_call
#define scenesettest_input ov030_0223a5f0_usa_call
#define scenesettest_draw ov030_0223a5f4_usa_call
#define scenesettest_button ov030_0223a5f8_usa_call
#define DWCUtilAutoConnect_FadeOut ov030_0223a5fc_usa_call
#define scenesettest_endScene1 ov030_0223a624_usa_call
#define scenesettestcomp_procInit ov030_0223a850_usa_call
#define scenesettestcomp_procInit1 ov030_0223a884_usa_call
#define scenesettestcomp_procScene ov030_0223a8a8_usa_call
#define scenesettestcomp_draw ov030_0223a8b8_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_EFFlCheck target_022429bc
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlEnable target_02229808
#define DWCUtilApSearch_DisableButtons target_02238ce8
#define scenesetsearch_endScene2 target_02238d58
#define scenesetselectap_procInit1 target_0223913c
#define scenesetselectap_input target_022391c0
#define scenesetselectap_button target_022392b8
#define scenesetselectway_procInit1 target_02239e14
#define scenesetselectway_input target_02239e8c
#define scenesetselectway_button target_0223a014
#define scenesetselectway_endScene1 target_0223a088
#define scenesettest_endScene2 target_0223a648
#define scenesettestcomp_wait target_0223a9b8
#define DWCi_WINlIsInit target_0223e818
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlEnd target_02229764
#define DWCi_WINlGet target_0223e804
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_WINlEnd target_0223e7c0
#define DWCi_STEPlGet target_0223d8d0
#define DWCi_BTNlDisable target_02229820
#define DWCi_EFFlWait target_02242be0
/* NAMES END */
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
