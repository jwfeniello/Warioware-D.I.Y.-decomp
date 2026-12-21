#include "wwdiy/dwc_util.h"

void scenesetaplist_procInit1(void);
void target_022324ac(void); /* scenesetaplist_procScene, below */
void scenesetaplist_input(void);
void scenesetaplist_draw(void);
void scenesetaplist_button(void);
void scenesetaplist_endScene1(void);
void target_02233520(void); /* scenesetaplist_procError1, below */
void target_0223378c(void); /* scenesetedit32_procInit1, below */
void target_02233808(void); /* scenesetedit32_procInit2, below */
void target_02233828(void); /* scenesetedit32_procScene, below */
void scenesetedit32_input(void);
void target_022339f8(void); /* scenesetedit32_draw, below */
void target_02233a18(void); /* scenesetedit32_endScene1, below */
void scenesetedit32_endScene2(void);
void scenesetedit32_procError1(void);
void sceneseteditaddress_procInit1(void);
void target_022343b8(void); /* sceneseteditaddress_procScene, below */
void sceneseteditaddress_input(void);
void target_0223476c(void); /* sceneseteditaddress_draw, below */
void target_0223478c(void); /* sceneseteditaddress_endScene1, below */
void sceneseteditaddress_endScene2(void);
void sceneseteditaddress_procError1(void);
void sceneseterror_initGraphics(void);
void sceneseterror_drawMessage(void);
void target_02235160(void); /* sceneseterror_procInit, below */
void sceneseterror_procInit1(void);

/* ---- "AOSS setup is complete" (scenesetaosscomplete.c) ---- */

/* Once it is faded out, goes on to the connection test. */
void DWCUtilPageMulti4_WaitFadeOut(void) {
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

/* ---- The access points found (scenesetaplist.c) ---- */

/* Fades the page in. */
void scenesetaplist_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_LIST_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_LIST_LAYERS);
    DWCi_ChangeScene(scenesetaplist_procInit1);
}

/* Once the buttons are in place, lets the player press them. */
void scenesetaplist_procInit2(void) {
    if (DWCi_BTNlGet() != DWC_UTIL_BUTTON_HIDDEN) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(target_022324ac); /* scenesetaplist_procScene */
    }
}

/* One frame of the page. */
void scenesetaplist_procScene(void) {
    scenesetaplist_input();
    scenesetaplist_draw();
    scenesetaplist_button();
}

/* A button was pressed: lets it be seen. */
void scenesetaplist_endScene(void) {
    DWCi_BTNlDisable();
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetaplist_endScene1);
}

/* Closes the message window at the press of its button. */
void scenesetaplist_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(target_02233520); /* scenesetaplist_procError1 */
    }
}

/* Once the message window is gone, back to the list. */
void scenesetaplist_procError1(void) {
    if (!DWCi_WINlIsInit()) {
        DWCi_BTNlEnable();
        DWCi_SBlEnable();
        DWCi_ChangeScene(target_022324ac); /* scenesetaplist_procScene */
    }
}

/* ---- Entering the SSID or the WEP key (scenesetedit32.c) ---- */

/* Fades the page in. */
void scenesetedit32_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(target_0223378c); /* scenesetedit32_procInit1 */
}

/* Once it is faded in, brings in the keyboard. Nothing can be erased from an
 * empty line, nor added to a full one. */
void scenesetedit32_procInit1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB) && !DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        DWCi_KBlInit();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_KEYBOARD_OPEN);
        if (gDwcUtilTextEntry->length == 0) {
            DWCi_KBlSetErase(0);
        }
        if (gDwcUtilTextEntry->length == DWC_UTIL_TEXT_ENTRY_MAX) {
            DWCi_KBlSetInput(0);
        }
        DWCi_ChangeScene(target_02233808); /* scenesetedit32_procInit2 */
    }
}

/* Waits for the keyboard. */
void scenesetedit32_procInit2(void) {
    if (DWCi_KBlGet() != DWC_UTIL_CODE_KEYBOARD_IDLE) {
        DWCi_ChangeScene(target_02233828); /* scenesetedit32_procScene */
    }
}

/* One frame of the page. */
void scenesetedit32_procScene(void) {
    scenesetedit32_input();
    target_022339f8(); /* scenesetedit32_draw */
}

/* Nothing on this page moves. */
void scenesetedit32_draw(void) {
}

/* The entry is over: lets the press be seen. */
void DWCUtilWepKeyboard_StartClose(void) {
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_02233a18); /* scenesetedit32_endScene1 */
}

/* Sends the keyboard away. */
void scenesetedit32_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_KBlEnd();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_KEYBOARD_CLOSE);
        DWCi_ChangeScene(scenesetedit32_endScene2);
    }
}

/* Closes the message window at the press of its button. */
void scenesetedit32_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(scenesetedit32_procError1);
    }
}

/* ---- Entering an address (sceneseteditaddress.c) ---- */

/* Fades the page in. */
void sceneseteditaddress_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(sceneseteditaddress_procInit1);
}

/* Waits for the number pad. */
void sceneseteditaddress_procInit2(void) {
    if (DWCi_KB10lGet() != DWC_UTIL_CODE_PAD_IDLE) {
        DWCi_ChangeScene(target_022343b8); /* sceneseteditaddress_procScene */
    }
}

/* One frame of the page. */
void sceneseteditaddress_procScene(void) {
    sceneseteditaddress_input();
    target_0223476c(); /* sceneseteditaddress_draw */
}

/* Nothing on this page moves. */
void sceneseteditaddress_draw(void) {
}

/* The entry is over: lets the press be seen. */
void DWCUtilAddressEdit_EndEntry(void) {
    DWCi_EFFlWait(DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0223478c); /* sceneseteditaddress_endScene1 */
}

/* Sends the number pad away. */
void sceneseteditaddress_endScene1(void) {
    if (!DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        DWCi_KB10lEnd();
        DWCi_SNDlPlay(DWC_UTIL_SOUND_KEYBOARD_CLOSE);
        DWCi_ChangeScene(sceneseteditaddress_endScene2);
    }
}

/* Closes the message window at the press of its button. */
void sceneseteditaddress_procError(void) {
    if (DWCi_WINlGet() == DWC_UTIL_WINDOW_FIRST) {
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        DWCi_WINlEnd();
        DWCi_ChangeScene(sceneseteditaddress_procError1);
    }
}

/* ---- The test failed (sceneseterror.c) ---- */

/* Shows why the connection test failed. */
void DWCi_SceneSetError(void) {
    sceneseterror_initGraphics();
    sceneseterror_drawMessage();
    DWCi_ChangeScene(target_02235160); /* sceneseterror_procInit */
}

/* Fades the page in. */
void sceneseterror_procInit(void) {
    DWCi_EFFlFade(DWC_UTIL_FADE_FROM_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_GXlVisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_ChangeScene(sceneseterror_procInit1);
}
