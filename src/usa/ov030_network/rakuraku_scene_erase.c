#include "wwdiy/dwc_util.h"

extern const char str_char_yb5Multi_nsc_l_02251158[];
extern const char str_char_yb5Multi_nsc_l_0225116c[];

void scenemenu_procInit2(void);
void scenemenu_endScene(void);
void scenemenu_dispPushButton(void);
void target_0222ef4c(void); /* sceneopterase_initGraphics, below */
void sceneopterase_procInit(void);
void sceneopterase_procInit2(void);
void sceneopterase_endScene(void);
void sceneopterase_endScene2(void);
void sceneopterase_procConfirm(void);

/* ---- Rakuraku setup (rakuraku.c) ---- */

/* The memory of the Rakuraku library. */
void *rakuraku_memAlloc(int size) {
    return DWCi_HEAPlAllocEx(size, 32);
}

void rakuraku_memFree(void *block) {
    DWCi_HEAPlFree2(block);
}

/* ---- Leaving (sceneend.c) ---- */

/* Once it is faded out, frees what all the scenes use and ends the program. */
void sceneend_endScene(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_TSKlOperate(DWC_UTIL_TASKS_FRAME, 0);
    DWCi_TSKlOperate(DWC_UTIL_TASKS_VBLANK, 0);
    DWCi_CEINlRelease(DWC_UTIL_SUB);
    DWCi_CEINlRelease(DWC_UTIL_MAIN);
    DWCi_HLlEnd();
    DWCi_FOCUSlEnd();
    DWCi_MSGlRelease(gDwcUtilMessageFile);
    DWCi_MSGlEnd();
    DWCi_SETTINGlEnd();
    DWCi_EndUtility();
}

/* ---- The first scene (sceneinit.c) ---- */

/* Once it is faded in, starts the scene the game asked for. */
void sceneinit_procWait(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    switch (DWCi_Entry()) {
    case 0:
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneMenu);
        break;
    case 1:
        DWCi_SetParam_(1, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectAp);
        break;
    }
}

/* ---- The menu: connection settings or options (scenemenu.c) ---- */

/* Once it is faded in, brings in the buttons. */
void scenemenu_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenemenu_procInit2);
}

/* "Cancel" leaves the program, "OK" goes to the menu item in focus. */
void scenemenu_button(void) {
    switch (DWCi_BTNlGet()) {
    case DWC_UTIL_BUTTON_CANCEL:
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
        DWCi_ChangeScene(DWCi_SceneEnd);
        break;
    case DWC_UTIL_BUTTON_CONFIRM:
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        scenemenu_dispPushButton();
        DWCi_ChangeScene(scenemenu_endScene);
        break;
    }
}

/* Once it is faded out, starts the scene of the menu item chosen. */
void scenemenu_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_FOCUSlDelete();
    DWCi_COMMENTlDelete();
    DWCi_ARClRelease(gDwcUtilTopMenu.palette);
    DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
    switch (gDwcUtilTopMenu.selection) {
    case 0:
        DWCi_SetParam_(1, 0);
        DWCi_ChangeScene(DWCi_SceneSetSelectAp);
        break;
    case 1:
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
        break;
    }
}

/* ---- "Erase your Nintendo WFC ID and connection settings?" (sceneopterase.c) ---- */

/* Asks whether to erase the Wi-Fi ID and all the settings. */
void DWCi_SceneOptErase(void) {
    gDwcUtilEraseConfirmed = 0;
    target_0222ef4c(); /* sceneopterase_initGraphics */
    DWCi_HLlLoad(18);
    /* "The Nintendo WFC ID and all connection settings saved on this Nintendo DS will ..." */
    DWCi_COMMENTlDispEx(59, -1, 0);
    /* "Are you sure you want to erase your Nintendo WFC ID and connection settings?" */
    DWCi_CMNlMsgDraw(23);
    DWCi_ChangeScene(sceneopterase_procInit);
}

/* Loads the background of the page. */
void sceneopterase_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_yb5Multi_nsc_l_02251158, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void sceneopterase_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(3);
    DWCi_ChangeScene(sceneopterase_procInit2);
}

/* "No" leaves the page, "yes" asks once more in a message window. */
void sceneopterase_button(void) {
    switch (DWCi_BTNlGet()) {
    case DWC_UTIL_BUTTON_CANCEL:
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CANCEL);
        DWCi_ChangeScene(sceneopterase_endScene);
        break;
    case DWC_UTIL_BUTTON_CONFIRM:
        DWCi_SNDlPlay(DWC_UTIL_SOUND_CONFIRM);
        /* "Data cannot be recovered once it has been erased. Are you sure you want to erase it?" */
        DWCi_WINlInitEx(24, 0, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(sceneopterase_procConfirm);
        break;
    }
}

/* Fades the page out; the upper screen stays when the settings are to be
 * erased. */
void sceneopterase_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    DWCi_BTNlEnd();
    if (gDwcUtilEraseConfirmed == 0) {
        DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(sceneopterase_endScene2);
}

/* ---- The settings are erased (sceneopterase1.c) ---- */

/* Loads the background of the page. */
void DWCUtilInfoMenu_LoadErasedGraphics(void) {
    DWCi_CMNlLoadResource(str_char_yb5Multi_nsc_l_0225116c, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}
