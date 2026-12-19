/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilInfoMenu_ErasedWaitFadeIn ov030_0222f3c0_usa_m2c
#define DWCUtilInfoMenu_LoadInfoGraphics ov030_0222f548_usa_m2c
#define DWCUtilInfoMenu_InfoWaitFadeIn ov030_0222f820_usa_m2c
#define sceneoptmenu_procInit1 ov030_0222fc7c_usa_m2c
#define sceneoptmenu_endScene1 ov030_0222feb0_usa_m2c
#define sceneoptmenu_endScene2 ov030_0222ff14_usa_m2c
#define sceneoptmovcomm_initGraphics ov030_02230114_usa_m2c
#define sceneoptmovcomm_procInit1 ov030_022301c8_usa_m2c
#define DWCi_EFFlCheck target_022429bc
#define DWCi_ChangeScene target_0222de28
#define gDwcUtilOptionMenu target_02255708
#define DWCi_SetParam_ target_0222de38
#define DWCi_CMNlButton target_02229ef0
#define str_char_jb5Info_nsc_l target_02251180
#define str_char_yb5Multi_nsc_l_0225120c target_0225120c
#define DWCUtilInfoMenu_ErasedWaitButtons target_0222f3ec
#define DWCUtilInfoMenu_InfoWaitButtons target_0222f85c
#define sceneoptmenu_procInit2 target_0222fcb8
#define DWCUtilTopMenu_MoveMain target_022301f8
#define DWCUtilTopMenu_OnMoveEvent target_022302cc
#define DWCi_CMNlLoadResource target_02229e60
#define GX_LoadBG2Scr target_02091c04
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_OBJlDelete target_022443c0
#define DWCi_FOCUSlDelete target_0222a254
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_ARClRelease target_02242078
#define DWCi_SceneMenu target_0222e98c
#define DWCi_SceneOptInfo target_0222f514
#define DWCi_SceneOptErase target_0222ef04
#define DWCi_SceneOptMovConfirm1 target_02230790
#define DWCi_MOVlChangeCallback target_0222e1c4
/* NAMES END */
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
