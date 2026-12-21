#include "wwdiy/dwc_util.h"

void SVC_WaitByLoop(int loops);
void PM_ForceToPowerOff(void);
void target_0222f13c(void); /* sceneopterase_endScene, below */
void sceneopterase_endScene1(void);
void DWCUtilInfoMenu_LoadErasedGraphics(void);
void target_0222f38c(void); /* DWCUtilInfoMenu_ErasedFadeIn, below */
void DWCUtilInfoMenu_ErasedWaitFadeIn(void);
void target_0222f414(void); /* DWCUtilInfoMenu_ErasedMain, below */
void target_0222f428(void); /* DWCUtilInfoMenu_ErasedHandleInput, below */
void target_0222f448(void); /* DWCUtilInfoMenu_ErasedDraw, below */
void target_0222f44c(void); /* DWCUtilInfoMenu_ErasedHandleChoice, below */
void target_0222f474(void); /* DWCUtilInfoMenu_ErasedDisableButtons, below */
void target_0222f494(void); /* DWCUtilInfoMenu_ErasedFadeOut, below */
void target_0222f4e0(void); /* DWCUtilInfoMenu_PowerOff, below */
void DWCUtilInfoMenu_LoadInfoGraphics(void);
void DWCUtilInfoMenu_DrawConsoleInfo(void);
void target_0222f7cc(void); /* DWCUtilInfoMenu_InfoFadeIn, below */
void DWCUtilInfoMenu_InfoWaitFadeIn(void);
void target_0222f884(void); /* DWCUtilInfoMenu_InfoMain, below */
void target_0222f898(void); /* DWCUtilInfoMenu_InfoHandleInput, below */
void target_0222f8b8(void); /* DWCUtilInfoMenu_InfoDraw, below */
void target_0222f8bc(void); /* DWCUtilInfoMenu_InfoHandleChoice, below */
void target_0222f8e4(void); /* DWCUtilInfoMenu_InfoDisableButtons, below */
void target_0222f904(void); /* DWCUtilInfoMenu_InfoFadeOut, below */
void target_0222f954(void); /* DWCUtilInfoMenu_InfoWaitFadeOut, below */
void sceneoptmenu_procInit1(void);

/* ---- "Erase your Nintendo WFC ID and connection settings?" (sceneopterase.c) ---- */

/* Nothing on this page moves. */
void sceneopterase_draw(void) {
}

/* A button was pressed: lets it be seen. */
void sceneopterase_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(sceneopterase_endScene1);
}

/* Once the message window is gone, leaves the page. */
void sceneopterase_procConfirm1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(target_0222f13c); /* sceneopterase_endScene */
    }
}

/* ---- The settings are erased (sceneopterase1.c) ---- */

/* Erases everything. The console has to be turned off afterwards. */
void DWCUtilInfoMenu_EraseSettings(void) {
    DWCUtilInfoMenu_LoadErasedGraphics();
    /* "Nintendo WFC configuration has been erased. The system will now shut down." */
    DWCi_CMNlMsgDraw(25);
    DWCi_SETTINGlEraseAll();
    DWCi_ChangeScene(target_0222f38c); /* DWCUtilInfoMenu_ErasedFadeIn */
}

/* Fades the page in. */
void DWCUtilInfoMenu_ErasedFadeIn(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(DWCUtilInfoMenu_ErasedWaitFadeIn);
}

/* Once the buttons are in place, lets the player press them. */
void DWCUtilInfoMenu_ErasedWaitButtons(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_0222f414); /* DWCUtilInfoMenu_ErasedMain */
    }
}

/* One frame of the page. */
void DWCUtilInfoMenu_ErasedMain(void) {
    target_0222f428(); /* DWCUtilInfoMenu_ErasedHandleInput */
    target_0222f448(); /* DWCUtilInfoMenu_ErasedDraw */
    target_0222f44c(); /* DWCUtilInfoMenu_ErasedHandleChoice */
}

/* A presses the button. */
void DWCUtilInfoMenu_ErasedHandleInput(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_A)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void DWCUtilInfoMenu_ErasedDraw(void) {
}

/* At the press of the button, shuts down. */
void DWCUtilInfoMenu_ErasedHandleChoice(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_ChangeScene(target_0222f474); /* DWCUtilInfoMenu_ErasedDisableButtons */
    }
}

/* A button was pressed: lets it be seen. */
void DWCUtilInfoMenu_ErasedDisableButtons(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0222f494); /* DWCUtilInfoMenu_ErasedFadeOut */
}

/* Fades both screens out slowly. */
void DWCUtilInfoMenu_ErasedFadeOut(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_EVERY_LAYER, 64);
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_EVERY_LAYER, 64);
        DWCi_ChangeScene(target_0222f4e0); /* DWCUtilInfoMenu_PowerOff */
    }
}

/* Once it is dark, waits a moment and turns the console off. */
void DWCUtilInfoMenu_PowerOff(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        SVC_WaitByLoop(0x1000000);
        PM_ForceToPowerOff();
    }
}

/* ---- "System information for this Nintendo DS" (sceneoptinfo.c) ---- */

/* Shows the MAC address and the Wi-Fi ID of the console. */
void DWCi_SceneOptInfo(void) {
    DWCUtilInfoMenu_LoadInfoGraphics();
    DWCi_HLlLoad(17);
    /* "System information for this Nintendo DS is displayed below." */
    DWCi_COMMENTlDispEx(58, -1, 0);
    DWCUtilInfoMenu_DrawConsoleInfo();
    DWCi_ChangeScene(target_0222f7cc); /* DWCUtilInfoMenu_InfoFadeIn */
}

/* Fades the page in. */
void DWCUtilInfoMenu_InfoFadeIn(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(DWCUtilInfoMenu_InfoWaitFadeIn);
}

/* Once the buttons are in place, lets the player press them. */
void DWCUtilInfoMenu_InfoWaitButtons(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_0222f884); /* DWCUtilInfoMenu_InfoMain */
    }
}

/* One frame of the page. */
void DWCUtilInfoMenu_InfoMain(void) {
    target_0222f898(); /* DWCUtilInfoMenu_InfoHandleInput */
    target_0222f8b8(); /* DWCUtilInfoMenu_InfoDraw */
    target_0222f8bc(); /* DWCUtilInfoMenu_InfoHandleChoice */
}

/* B presses the button. */
void DWCUtilInfoMenu_InfoHandleInput(void) {
    if (DWCi_IPTlCheckTrigger(DWC_UTIL_KEY_B)) {
        DWCi_BTNlSet(DWC_UTIL_BUTTON_CANCEL);
    }
}

/* Nothing on this page moves. */
void DWCUtilInfoMenu_InfoDraw(void) {
}

/* At the press of the button, goes back. */
void DWCUtilInfoMenu_InfoHandleChoice(void) {
    if (DWCi_BTNlGet() == DWC_UTIL_BUTTON_CANCEL) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
        DWCi_ChangeScene(target_0222f8e4); /* DWCUtilInfoMenu_InfoDisableButtons */
    }
}

/* A button was pressed: lets it be seen. */
void DWCUtilInfoMenu_InfoDisableButtons(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0222f904); /* DWCUtilInfoMenu_InfoFadeOut */
}

/* Fades the page out. */
void DWCUtilInfoMenu_InfoFadeOut(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_BTNlEnd();
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
        DWCi_ChangeScene(target_0222f954); /* DWCUtilInfoMenu_InfoWaitFadeOut */
    }
}

/* Once it is faded out, goes back to the options menu. */
void DWCUtilInfoMenu_InfoWaitFadeOut(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN) && DWCi_BTNlIsEnd()) {
        DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
        DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
    }
}

/* ---- The options menu (sceneoptmenu.c) ---- */

/* Fades the page in. */
void sceneoptmenu_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
    DWCi_ChangeScene(sceneoptmenu_procInit1);
}
