/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define rakuraku_memAlloc ov030_0222e630_usa_m2c
#define rakuraku_memFree ov030_0222e640_usa_m2c
#define sceneend_endScene ov030_0222e688_usa_m2c
#define sceneinit_procWait ov030_0222e918_usa_m2c
#define scenemenu_procInit1 ov030_0222eb48_usa_m2c
#define scenemenu_button ov030_0222ecf0_usa_m2c
#define scenemenu_endScene2 ov030_0222edac_usa_m2c
#define DWCi_SceneOptErase ov030_0222ef04_usa_m2c
#define sceneopterase_initGraphics ov030_0222ef4c_usa_m2c
#define sceneopterase_procInit1 ov030_0222f020_usa_m2c
#define sceneopterase_button ov030_0222f0d4_usa_m2c
#define sceneopterase_endScene1 ov030_0222f15c_usa_m2c
#define DWCUtilInfoMenu_LoadErasedGraphics ov030_0222f30c_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlCheck target_022429bc
#define DWCi_SetParam_ target_0222de38
#define DWCi_SNDlPlay target_0223d1e0
#define str_char_yb5Multi_nsc_l_02251158 target_02251158
#define str_char_yb5Multi_nsc_l_0225116c target_0225116c
#define scenemenu_procInit2 target_0222eb84
#define scenemenu_endScene target_0222ed40
#define scenemenu_dispPushButton target_0222eec4
#define sceneopterase_procInit target_0222efcc
#define sceneopterase_procInit2 target_0222f05c
#define sceneopterase_endScene target_0222f13c
#define sceneopterase_endScene2 target_0222f1c0
#define sceneopterase_procConfirm target_0222f278
#define DWCi_TSKlOperate target_02244c98
#define DWCi_CEINlRelease target_022426f0
#define DWCi_SceneSetSelectAp target_02238e70
#define DWCi_CMNlButton target_02229ef0
#define DWCi_BTNlGet target_02229794
#define gDwcUtilTopMenu target_022556fc
#define DWCi_GXlInvisible target_02243524
#define gDwcUtilEraseConfirmed target_02255704
#define DWCi_CMNlLoadResource target_02229e60
#define GX_LoadBG2Scr target_02091c04
#define DWCi_EFFlFade target_022429e0
#define DWCi_HEAPlAllocEx target_022438b4
#define DWCi_HEAPlFree2 target_0224391c
#define DWCi_HLlEnd target_0222a30c
#define DWCi_FOCUSlEnd target_0222a090
#define DWCi_MSGlRelease target_0222dff0
#define gDwcUtilMessageFile target_022556f8
#define DWCi_MSGlEnd target_0222df84
#define DWCi_SETTINGlEnd target_0223c5c4
#define DWCi_EndUtility target_0222def4
#define DWCi_Entry target_0222dec0
#define DWCi_SceneMenu target_0222e98c
#define DWCi_SceneEnd target_0222e64c
#define DWCi_FOCUSlDelete target_0222a254
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_ARClRelease target_02242078
#define DWCi_SceneOptMenu target_0222f9c4
#define DWCi_HLlLoad target_0222a320
#define DWCi_COMMENTlDispEx target_02229cf4
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_WINlInitEx target_0223e494
#define DWCi_BTNlDisable target_02229820
#define DWCi_BTNlEnd target_02229764
/* NAMES END */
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
