#include "wwdiy/dwc_util.h"

void SVC_WaitByLoop(int loops);
void PM_ForceToPowerOff(void);
void target_0222fce0(void); /* sceneoptmenu_procScene, below */
void sceneoptmenu_input(void);
void target_0222fde8(void); /* sceneoptmenu_draw, below */
void sceneoptmenu_button(void);
void sceneoptmenu_endScene1(void);
void sceneoptmovcomm_initGraphics(void);
void target_02230194(void); /* sceneoptmovcomm_procInit, below */
void sceneoptmovcomm_procInit1(void);
void target_02230208(void); /* DWCUtilTopMenu_MoveHandleInput, below */
void target_0223020c(void); /* sceneoptmovcomm_draw, below */
void DWCUtilTopMenu_MoveWaitFadeOut(void);
void target_02230374(void); /* sceneoptmovcomplete_initGraphics, below */
void target_022303dc(void); /* sceneoptmovcomplete_procInit, below */
void sceneoptmovcomplete_procInit1(void);
void target_02230464(void); /* sceneoptmovcomplete_procScene, below */
void target_02230478(void); /* sceneoptmovcomplete_input, below */
void target_02230498(void); /* DWCUtilInfoMenu_MovCompleteDraw, below */
void target_0223049c(void); /* sceneoptmovcomplete_button, below */
void target_022304c4(void); /* sceneoptmovcomplete_endScene, below */
void target_022304e4(void); /* sceneoptmovcomplete_endScene1, below */
void target_02230530(void); /* sceneoptmovcomplete_endScene2, below */
void target_02230584(void); /* DWCUtilTopMenu_SetInstructionsPriorities, below */
void target_022305ec(void); /* DWCUtilTopMenu_InstructionsFadeIn, below */
void DWCUtilTopMenu_InstructionsWaitFadeIn(void);

/* ---- The options menu (sceneoptmenu.c) ---- */

/* Once the buttons are in place, lets the player press them. */
void sceneoptmenu_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_0222fce0); /* sceneoptmenu_procScene */
    }
}

/* One frame of the page. */
void sceneoptmenu_procScene(void) {
    sceneoptmenu_input();
    target_0222fde8(); /* sceneoptmenu_draw */
    sceneoptmenu_button();
}

/* Nothing on this page moves. */
void sceneoptmenu_draw(void) {
}

/* A button was pressed: lets it be seen. */
void sceneoptmenu_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(sceneoptmenu_endScene1);
}

/* ---- "Transferring Nintendo WFC configuration" (sceneoptmovcomm.c) ---- */

/* Shows that the configuration is being transferred. */
void DWCi_SceneOptMovComm(void) {
    sceneoptmovcomm_initGraphics();
    /* "Transferring Nintendo WFC configuration. Do not shut down the system." */
    DWCi_CMNlMsgDraw(30);
    DWCi_ANIMElInitEx(0);
    DWCi_ICONlInit(1);
    DWCi_SNDlPlay(DWC_UTIL_SOUND_WAITING);
    DWCi_ChangeScene(target_02230194); /* sceneoptmovcomm_procInit */
}

/* Fades the page in. */
void sceneoptmovcomm_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(sceneoptmovcomm_procInit1);
}

/* One frame of the page. */
void DWCUtilTopMenu_MoveMain(void) {
    target_02230208(); /* DWCUtilTopMenu_MoveHandleInput */
    target_0223020c(); /* sceneoptmovcomm_draw */
}

/* There is nothing to press during the transfer. */
void DWCUtilTopMenu_MoveHandleInput(void) {
}

/* Nothing on this page moves. */
void sceneoptmovcomm_draw(void) {
}

/* Fades the page out. */
void DWCUtilTopMenu_MoveFadeOut(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(DWCUtilTopMenu_MoveWaitFadeOut);
}

/* ---- The configuration has been transferred (sceneoptmovcomplete.c) ---- */

/* Tells that the configuration was transferred; the console has to be turned
 * off. */
void DWCi_SceneOptMovComplete(void) {
    target_02230374(); /* sceneoptmovcomplete_initGraphics */
    /* "Nintendo WFC configuration has been transferred. The system will now shut down." */
    DWCi_CMNlMsgDraw(31);
    DWCi_ChangeScene(target_022303dc); /* sceneoptmovcomplete_procInit */
}

/* Puts the backgrounds behind the sprites. */
void sceneoptmovcomplete_initGraphics(void) {
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Fades the page in. */
void sceneoptmovcomplete_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(sceneoptmovcomplete_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void sceneoptmovcomplete_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_02230464); /* sceneoptmovcomplete_procScene */
    }
}

/* One frame of the page. */
void sceneoptmovcomplete_procScene(void) {
    target_02230478(); /* sceneoptmovcomplete_input */
    target_02230498(); /* DWCUtilInfoMenu_MovCompleteDraw */
    target_0223049c(); /* sceneoptmovcomplete_button */
}

/* A presses the button. */
void sceneoptmovcomplete_input(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_A)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void DWCUtilInfoMenu_MovCompleteDraw(void) {
}

/* At the press of the button, shuts down. */
void sceneoptmovcomplete_button(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_ChangeScene(target_022304c4); /* sceneoptmovcomplete_endScene */
    }
}

/* A button was pressed: lets it be seen. */
void sceneoptmovcomplete_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_022304e4); /* sceneoptmovcomplete_endScene1 */
}

/* Fades both screens out slowly. */
void sceneoptmovcomplete_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_EVERY_LAYER, 64);
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_EVERY_LAYER, 64);
        DWCi_ChangeScene(target_02230530); /* sceneoptmovcomplete_endScene2 */
    }
}

/* Once it is dark, waits a moment and turns the console off. */
void sceneoptmovcomplete_endScene2(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        SVC_WaitByLoop(0x1000000);
        PM_ForceToPowerOff();
    }
}

/* ---- What the transfer does (sceneoptmovconfirm.c) ---- */

/* Explains the transfer. */
void DWCi_SceneOptMovConfirm(void) {
    target_02230584(); /* DWCUtilTopMenu_SetInstructionsPriorities */
    /* "This utility transfers the Nintendo WFC configuration saved on this system to ..." */
    DWCi_CMNlMsgDraw(26);
    DWCi_ChangeScene(target_022305ec); /* DWCUtilTopMenu_InstructionsFadeIn */
}

/* Puts the backgrounds behind the sprites. */
void DWCUtilTopMenu_SetInstructionsPriorities(void) {
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Fades the page in. */
void DWCUtilTopMenu_InstructionsFadeIn(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(DWCUtilTopMenu_InstructionsWaitFadeIn);
}
