#include "wwdiy/dwc_util.h"

extern const char str_char_jb5Info_nsc_l[];
extern const char str_char_yb5Multi_nsc_l_0225120c[];

void DWCUtilInfoMenu_ErasedWaitButtons(void);
void DWCUtilInfoMenu_InfoWaitButtons(void);
void sceneoptmenu_procInit2(void);
void target_0222ff14(void); /* sceneoptmenu_endScene2, below */
void DWCUtilTopMenu_MoveMain(void);
void DWCUtilTopMenu_OnMoveEvent(int event);

/* ---- The settings are erased (sceneopterase1.c) ---- */

/* Once it is faded in, brings in the buttons. */
void DWCUtilInfoMenu_ErasedWaitFadeIn(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(5);
    DWCi_ChangeScene(DWCUtilInfoMenu_ErasedWaitButtons);
}

/* ---- "System information for this Nintendo DS" (sceneoptinfo.c) ---- */

/* Loads the background of the page. */
void DWCUtilInfoMenu_LoadInfoGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jb5Info_nsc_l, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void DWCUtilInfoMenu_InfoWaitFadeIn(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(2);
    DWCi_ChangeScene(DWCUtilInfoMenu_InfoWaitButtons);
}

/* ---- The options menu (sceneoptmenu.c) ---- */

/* Once it is faded in, brings in the buttons. */
void sceneoptmenu_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(sceneoptmenu_procInit2);
}

/* Fades the page out, with the buttons if an item was chosen. */
void sceneoptmenu_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (gDwcUtilOptionMenu.chosen != 0) {
        DWCi_BTNlEnd();
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0222ff14); /* sceneoptmenu_endScene2 */
}

/* Once it is faded out, starts the scene of the item chosen, or goes back to
 * the menu. */
void sceneoptmenu_endScene2(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_OBJlDelete(gDwcUtilOptionMenu.cursor);
    DWCi_FOCUSlDelete();
    DWCi_COMMENTlDelete();
    DWCi_ARClRelease(gDwcUtilOptionMenu.palette);
    DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
    if (gDwcUtilOptionMenu.chosen == 0) {
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneMenu);
        return;
    }
    switch (gDwcUtilOptionMenu.selection) {
    case 0:
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptInfo);
        break;
    case 1:
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptErase);
        break;
    case 2:
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMovConfirm1);
        break;
    }
}

/* ---- "Transferring Nintendo WFC configuration" (sceneoptmovcomm.c) ---- */

/* Loads the background of the page. */
void sceneoptmovcomm_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_yb5Multi_nsc_l_0225120c, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, listens for the end of the transfer. */
void sceneoptmovcomm_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_MOVlChangeCallback(DWCUtilTopMenu_OnMoveEvent);
    DWCi_ChangeScene(DWCUtilTopMenu_MoveMain);
}
