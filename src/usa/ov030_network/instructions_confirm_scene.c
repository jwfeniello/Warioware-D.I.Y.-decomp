#include "wwdiy/dwc_util.h"

void target_02230684(void); /* DWCUtilTopMenu_InstructionsMain, below */
void target_02230698(void); /* DWCUtilTopMenu_InstructionsHandleInput, below */
void target_022306b8(void); /* DWCUtilTopMenu_InstructionsDraw, below */
void target_022306bc(void); /* DWCUtilTopMenu_InstructionsHandleChoice, below */
void target_022306e4(void); /* DWCUtilTopMenu_InstructionsDisableButtons, below */
void target_02230704(void); /* DWCUtilTopMenu_InstructionsFadeOut, below */
void target_02230740(void); /* DWCUtilTopMenu_InstructionsWaitFadeOut, below */
void sceneoptmovconfirm1_procInit1(void);
void target_02230900(void); /* sceneoptmovconfirm1_procScene, below */
void target_02230914(void); /* sceneoptmovconfirm1_input, below */
void target_0223094c(void); /* sceneoptmovconfirm1_draw, below */
void sceneoptmovconfirm1_button(void);
void sceneoptmovconfirm1_endScene1(void);
void target_02230bac(void); /* sceneoptmovdisconnect_procInit1, below */
void target_02230bdc(void); /* sceneoptmovdisconnect_procScene, below */
void target_02230bec(void); /* sceneoptmovdisconnect_draw, below */
void target_02230c2c(void); /* sceneoptmovdisconnect_endScene1, below */
void sceneoptmovdisconnect_wait(void);
void target_02230e58(void); /* sceneoptmovfailure_procScene, below */
void target_02230e6c(void); /* sceneoptmovfailure_input, below */
void target_02230ea4(void); /* sceneoptmovfailure_draw, below */
void sceneoptmovfailure_button(void);

/* ---- What the transfer does (sceneoptmovconfirm.c) ---- */

/* Once the buttons are in place, lets the player press them. */
void DWCUtilTopMenu_InstructionsWaitButtons(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_02230684); /* DWCUtilTopMenu_InstructionsMain */
    }
}

/* One frame of the page. */
void DWCUtilTopMenu_InstructionsMain(void) {
    target_02230698(); /* DWCUtilTopMenu_InstructionsHandleInput */
    target_022306b8(); /* DWCUtilTopMenu_InstructionsDraw */
    target_022306bc(); /* DWCUtilTopMenu_InstructionsHandleChoice */
}

/* A presses the button. */
void DWCUtilTopMenu_InstructionsHandleInput(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_A)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void DWCUtilTopMenu_InstructionsDraw(void) {
}

/* At the press of the button, goes on. */
void DWCUtilTopMenu_InstructionsHandleChoice(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_ChangeScene(target_022306e4); /* DWCUtilTopMenu_InstructionsDisableButtons */
    }
}

/* A button was pressed: lets it be seen. */
void DWCUtilTopMenu_InstructionsDisableButtons(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02230704); /* DWCUtilTopMenu_InstructionsFadeOut */
}

/* Fades the page out. */
void DWCUtilTopMenu_InstructionsFadeOut(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_BTNlEnd();
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
        DWCi_ChangeScene(target_02230740); /* DWCUtilTopMenu_InstructionsWaitFadeOut */
    }
}

/* Once it is faded out, waits for the other console. */
void DWCUtilTopMenu_InstructionsWaitFadeOut(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_MAIN) && DWCi_BTNlIsEnd()) {
        DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
        DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMovWait);
    }
}

/* ---- "It will be erased on this system. Proceed?" (sceneoptmovconfirm1.c) ---- */

/* Fades the page in. */
void sceneoptmovconfirm1_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(sceneoptmovconfirm1_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void sceneoptmovconfirm1_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_02230900); /* sceneoptmovconfirm1_procScene */
    }
}

/* One frame of the page. */
void sceneoptmovconfirm1_procScene(void) {
    target_02230914(); /* sceneoptmovconfirm1_input */
    target_0223094c(); /* sceneoptmovconfirm1_draw */
    sceneoptmovconfirm1_button();
}

/* A and B press the buttons. */
void sceneoptmovconfirm1_input(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_A)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CONFIRM);
    }
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void sceneoptmovconfirm1_draw(void) {
}

/* A button was pressed: lets it be seen. */
void sceneoptmovconfirm1_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(sceneoptmovconfirm1_endScene1);
}

/* ---- The other console cancelled the transfer (sceneoptmovdisconnect.c) ---- */

/* Fades the page in. */
void sceneoptmovdisconnect_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(target_02230bac); /* sceneoptmovdisconnect_procInit1 */
}

/* Waits for the page to fade in and the wireless part to end. */
void sceneoptmovdisconnect_procInit1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_MAIN) && DWCi_MOVlIsEnd()) {
        DWCi_ChangeScene(target_02230bdc); /* sceneoptmovdisconnect_procScene */
    }
}

/* One frame of the page. */
void sceneoptmovdisconnect_procScene(void) {
    sceneoptmovdisconnect_wait();
    target_02230bec(); /* sceneoptmovdisconnect_draw */
}

/* Nothing on this page moves. */
void sceneoptmovdisconnect_draw(void) {
}

/* Fades the page out. */
void DWCUtilTimedNotice_FadeOut(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02230c2c); /* sceneoptmovdisconnect_endScene1 */
}

/* Once it is faded out, goes back to the options menu. */
void sceneoptmovdisconnect_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
        DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
    }
}

/* ---- The transfer failed: again? (sceneoptmovfailure.c) ---- */

/* Once the buttons are in place and the wireless part has ended, lets the
 * player press them. */
void sceneoptmovfailure_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN && DWCi_MOVlIsEnd()) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_02230e58); /* sceneoptmovfailure_procScene */
    }
}

/* One frame of the page. */
void sceneoptmovfailure_procScene(void) {
    target_02230e6c(); /* sceneoptmovfailure_input */
    target_02230ea4(); /* sceneoptmovfailure_draw */
    sceneoptmovfailure_button();
}

/* A and B press the buttons. */
void sceneoptmovfailure_input(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_A)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CONFIRM);
    }
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void sceneoptmovfailure_draw(void) {
}
