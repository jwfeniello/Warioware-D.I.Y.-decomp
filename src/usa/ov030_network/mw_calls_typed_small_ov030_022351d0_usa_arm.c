/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneseterror_procInit2 ov030_022351d0_usa_call
#define sceneseterror_procScene ov030_022351f8_usa_call
#define sceneseterror_input ov030_0223520c_usa_call
#define sceneseterror_draw ov030_0223522c_usa_call
#define sceneseterror_button ov030_02235230_usa_call
#define sceneseterror_endScene ov030_02235258_usa_call
#define sceneseterror_endScene1 ov030_02235278_usa_call
#define DWCi_SetErrorCode ov030_0223537c_usa
#define DWCUtilAddressSettings_FadeIn ov030_022357d8_usa_call
#define DWCUtilAddressSettings_WaitFadeIn ov030_0223582c_usa_call
#define DWCUtilAddressSettings_Main ov030_02235860_usa_call
#define DWCUtilAddressSettings_StartExit ov030_02235ff4_usa_call
#define DWCUtilAddressSettings_FadeOut ov030_02236014_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_EFFlCheck target_022429bc
#define sceneseterror_endScene2 target_022352c8
#define DWCUtilAddressSettings_HandleInput target_02235870
#define DWCUtilAddressSettings_HandleScrollbar target_02235d98
#define DWCUtilAddressSettings_WaitFadeOut target_02236060
#define DWCi_BTNlGet target_02229794
#define DWCi_EFFlWait target_02242be0
#define DWCi_GXlVisible target_022434d0
#define DWCi_BTNlEnable target_02229808
#define DWCi_IPTlCheckTrigger target_02243cbc
#define DWCi_BTNlSet target_022297a8
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_BTNlDisable target_02229820
#define DWCi_BTNlEnd target_02229764
#define DWCi_SceneSetError target_02234d50
#define gDwcUtilErrorCode target_02255748
#define DWCi_SBlDisable target_0223bb84
/* NAMES END */
#include "wwdiy/dwc_util.h"

void target_022351f8(void); /* sceneseterror_procScene, below */
void target_0223520c(void); /* sceneseterror_input, below */
void target_0223522c(void); /* sceneseterror_draw, below */
void target_02235230(void); /* sceneseterror_button, below */
void target_02235258(void); /* sceneseterror_endScene, below */
void target_02235278(void); /* sceneseterror_endScene1, below */
void sceneseterror_endScene2(void);
void target_0223582c(void); /* DWCUtilAddressSettings_WaitFadeIn, below */
void target_02235860(void); /* DWCUtilAddressSettings_Main, below */
void DWCUtilAddressSettings_HandleInput(void);
void DWCUtilAddressSettings_HandleScrollbar(void);
void target_02236014(void); /* DWCUtilAddressSettings_FadeOut, below */
void DWCUtilAddressSettings_WaitFadeOut(void);

/* ---- The test failed (sceneseterror.c) ---- */

/* Once the buttons are in place, lets the player press them. */
void sceneseterror_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_022351f8); /* sceneseterror_procScene */
    }
}

/* One frame of the page. */
void sceneseterror_procScene(void) {
    target_0223520c(); /* sceneseterror_input */
    target_0223522c(); /* sceneseterror_draw */
    target_02235230(); /* sceneseterror_button */
}

/* A presses the button. */
void sceneseterror_input(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_A)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void sceneseterror_draw(void) {
}

/* At the press of the button, leaves the page. */
void sceneseterror_button(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_ChangeScene(target_02235258); /* sceneseterror_endScene */
    }
}

/* A button was pressed: lets it be seen. */
void sceneseterror_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02235278); /* sceneseterror_endScene1 */
}

/* Fades the page out. */
void sceneseterror_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_BTNlEnd();
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
        DWCi_ChangeScene(sceneseterror_endScene2);
    }
}

/* Sets the error code to show (DWCi_SceneSetError). */
void DWCi_SetErrorCode(int code) {
    gDwcUtilErrorCode = code;
}

/* ---- The list of settings (scenesetlist.c) ---- */

/* Fades the page in. */
void DWCUtilAddressSettings_FadeIn(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_LIST_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_LIST_LAYERS);
    DWCi_ChangeScene(target_0223582c); /* DWCUtilAddressSettings_WaitFadeIn */
}

/* Waits for the page to fade in. */
void DWCUtilAddressSettings_WaitFadeIn(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_ChangeScene(target_02235860); /* DWCUtilAddressSettings_Main */
    }
}

/* One frame of the list. */
void DWCUtilAddressSettings_Main(void) {
    DWCUtilAddressSettings_HandleInput();
    DWCUtilAddressSettings_HandleScrollbar();
}

/* Something was chosen: lets it be seen. */
void DWCUtilAddressSettings_StartExit(void) {
    DWCi_SBlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02236014); /* DWCUtilAddressSettings_FadeOut */
}

/* Fades the list out. */
void DWCUtilAddressSettings_FadeOut(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_LIST_LAYERS, DWC_UTIL_FADE_FRAMES);
        DWCi_ChangeScene(DWCUtilAddressSettings_WaitFadeOut);
    }
}
