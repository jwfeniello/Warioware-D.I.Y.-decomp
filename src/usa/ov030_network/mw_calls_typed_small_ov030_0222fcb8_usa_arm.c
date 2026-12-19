/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneoptmenu_procInit2 ov030_0222fcb8_usa_call
#define sceneoptmenu_procScene ov030_0222fce0_usa_call
#define sceneoptmenu_draw ov030_0222fde8_usa_call
#define sceneoptmenu_endScene ov030_0222fe90_usa_call
#define DWCi_SceneOptMovComm ov030_022300dc_usa_call
#define sceneoptmovcomm_procInit ov030_02230194_usa_call
#define DWCUtilTopMenu_MoveMain ov030_022301f8_usa_call
#define DWCUtilTopMenu_MoveHandleInput ov030_02230208_usa_call
#define sceneoptmovcomm_draw ov030_0223020c_usa_call
#define DWCUtilTopMenu_MoveFadeOut ov030_02230210_usa_call
#define DWCi_SceneOptMovComplete ov030_02230354_usa_call
#define sceneoptmovcomplete_initGraphics ov030_02230374_usa_body
#define sceneoptmovcomplete_procInit ov030_022303dc_usa_call
#define sceneoptmovcomplete_procInit2 ov030_0223043c_usa_call
#define sceneoptmovcomplete_procScene ov030_02230464_usa_call
#define sceneoptmovcomplete_input ov030_02230478_usa_call
#define DWCUtilInfoMenu_MovCompleteDraw ov030_02230498_usa_call
#define sceneoptmovcomplete_button ov030_0223049c_usa_call
#define sceneoptmovcomplete_endScene ov030_022304c4_usa_call
#define sceneoptmovcomplete_endScene1 ov030_022304e4_usa_call
#define sceneoptmovcomplete_endScene2 ov030_02230530_usa_call
#define DWCi_SceneOptMovConfirm ov030_02230564_usa_call
#define DWCUtilTopMenu_SetInstructionsPriorities ov030_02230584_usa_call
#define DWCUtilTopMenu_InstructionsFadeIn ov030_022305ec_usa_call
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_BTNlGet target_02229794
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_GXlVisible target_022434d0
#define DWCi_EFFlCheck target_022429bc
#define SVC_WaitByLoop target_02094bdc
#define PM_ForceToPowerOff target_0209bbe4
#define sceneoptmenu_input target_0222fcf4
#define sceneoptmenu_button target_0222fdec
#define sceneoptmenu_endScene1 target_0222feb0
#define sceneoptmovcomm_initGraphics target_02230114
#define sceneoptmovcomm_procInit1 target_022301c8
#define DWCUtilTopMenu_MoveWaitFadeOut target_02230238
#define sceneoptmovcomplete_procInit1 target_02230410
#define DWCUtilTopMenu_InstructionsWaitFadeIn target_02230620
#define DWCi_BTNlEnable target_02229808
#define DWCi_BTNlDisable target_02229820
#define DWCi_EFFlWait target_02242be0
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_ANIMElInitEx target_02229494
#define DWCi_ICONlInit target_0222a3ec
#define DWCi_IPTlCheckTrigger target_02243cbc
#define DWCi_BTNlSet target_022297a8
/* NAMES END */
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
