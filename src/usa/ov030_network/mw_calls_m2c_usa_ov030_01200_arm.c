/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SceneSetTestComplete ov030_0223a7b4_usa_m2c
#define scenesettestcomp_initGraphics ov030_0223a7e4_usa_m2c
#define DWCUtilAutoConnectOk_FadeOut ov030_0223a8bc_usa_m2c
#define scenesettestcomp_endScene1 ov030_0223a914_usa_m2c
#define DWCi_SceneSetTestConfirm ov030_0223aa28_usa_m2c
#define scenesettestconfirm_initGraphics ov030_0223aa80_usa_m2c
#define DWCi_SceneSetUsbComplete ov030_0223ac7c_usa_m2c
#define scenesetusbcomplete_initGraphics ov030_0223acbc_usa_m2c
#define DWCi_SceneSetUsbReady ov030_0223ae88_usa_m2c
#define scenesetusbready_initGraphics ov030_0223aed8_usa_m2c
#define scenesetusbready_procInit1 ov030_0223afd4_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_CMNlLoadResource target_02229e60
#define GX_LoadBG2Scr target_02091c04
#define DWCi_EFFlCheck target_022429bc
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_GetParam2_ target_0222de88
#define str_char_xb4Multi_nsc_l_02251674 target_02251674
#define str_char_xb4None_nsc_l_02251688 target_02251688
#define str_char_xb4Multi_nsc_l_0225169c target_0225169c
#define str_char_jbBgStep2_ncg_l_022516b0 target_022516b0
#define str_char_ybBgStep2_ncl_l_022516c8 target_022516c8
#define str_char_xb3Multi_nsc_l target_022516e0
#define scenesettestcomp_procInit target_0223a850
#define scenesettestconfirm_procInit target_0223aaec
#define scenesetusbcomplete_procInit target_0223ad3c
#define scenesetusbready_procInit target_0223af80
#define scenesetusbready_procInit2 target_0223b010
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlInvisible target_02243524
#define DWCi_COMMENTlDispEx target_02229cf4
#define DWCi_HLlLoad target_0222a320
#define gDwcUtilTestDoneFrames target_02255784
#define DWCi_STEPlEnd target_0223d7c8
#define DWCi_STEPlIsEnd target_0223dcf0
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_SetParam_ target_0222de38
#define DWCi_SetParam2_ target_0222de74
#define DWCUtilAddressSettings_Init target_0223538c
#define DWCi_SceneMenu target_0222e98c
#define DWCi_SEARCHlEnd target_0223c11c
#define DWCi_HLlLoadSet target_0222a37c
#define DWCi_SETTINGlSet target_0223cadc
#define gDwcUtilUsbDoneFrames target_02255788
#define DWCi_SNDlPlay target_0223d1e0
#define gDwcUtilUsbReadyConfirmed target_0225578c
#define DWCi_CMNlStep target_02229ea0
#define GX_LoadBG2Char target_02091e44
#define GX_LoadBGPltt target_0209182c
#define DWCi_CMNlButton target_02229ef0
/* NAMES END */
#include "wwdiy/dwc_util.h"

extern const char str_char_xb4Multi_nsc_l_02251674[];
extern const char str_char_xb4None_nsc_l_02251688[];
extern const char str_char_xb4Multi_nsc_l_0225169c[];
extern const char str_char_jbBgStep2_ncg_l_022516b0[];
extern const char str_char_ybBgStep2_ncl_l_022516c8[];
extern const char str_char_xb3Multi_nsc_l[];

void target_0223a7e4(void); /* scenesettestcomp_initGraphics, below */
void scenesettestcomp_procInit(void);
void target_0223a914(void); /* scenesettestcomp_endScene1, below */
void target_0223aa80(void); /* scenesettestconfirm_initGraphics, below */
void scenesettestconfirm_procInit(void);
void target_0223acbc(void); /* scenesetusbcomplete_initGraphics, below */
void scenesetusbcomplete_procInit(void);
void target_0223aed8(void); /* scenesetusbready_initGraphics, below */
void scenesetusbready_procInit(void);
void scenesetusbready_procInit2(void);

/* ---- "Connection successful." (scenesettestcomp.c) ---- */

/* Tells that the test worked. */
void DWCi_SceneSetTestComplete(void) {
    gDwcUtilTestDoneFrames = 0;
    target_0223a7e4(); /* scenesettestcomp_initGraphics */
    /* "Connection successful." */
    DWCi_CMNlMsgDraw(45);
    DWCi_ChangeScene(scenesettestcomp_procInit);
}

/* Loads the background of the page. */
void scenesettestcomp_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_02251674, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Fades the page out; after a finished setup the step marks go too. */
void DWCUtilAutoConnectOk_FadeOut(void) {
    s32 from;

    DWCi_GetParam2_(NULL, &from);
    if (from != 0) {
        DWCi_STEPlEnd();
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(target_0223a914); /* scenesettestcomp_endScene1 */
}

/* Once it is faded out, goes back to the list of settings if the test was
 * started there, else to the menu. */
void scenesettestcomp_endScene1(void) {
    s32 from;

    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if (!DWCi_STEPlIsEnd()) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    DWCi_COMMENTlDelete();
    DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    DWCi_SetParam_(2, 1);
    DWCi_GetParam2_(NULL, &from);
    if (from == 0) {
        DWCi_SetParam2_(0, 0);
        DWCi_ChangeScene(DWCUtilAddressSettings_Init);
        return;
    }
    DWCi_ChangeScene(DWCi_SceneMenu);
}

/* ---- "Tap OK to start a connection test." (scenesettestconfirm.c) ---- */

/* Offers the connection test after a setup. Value 3 of the scene: 1 the
 * settings still have to be saved, 2 from the USB Connector. */
void DWCi_SceneSetTestConfirm(void) {
    s32 from;

    DWCi_SEARCHlEnd();
    DWCi_GetParam2_(NULL, &from);
    target_0223aa80(); /* scenesettestconfirm_initGraphics */
    /* "Now conducting a test to make sure you can connect using these settings..." */
    DWCi_COMMENTlDispEx(49, -1, 0);
    if (from != 2) {
        DWCi_HLlLoadSet();
    }
    if (from == 1) {
        DWCi_SETTINGlSet();
    }
    DWCi_ChangeScene(scenesettestconfirm_procInit);
}

/* Loads the background of the page. */
void scenesettestconfirm_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_xb4None_nsc_l_02251688, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* ---- The USB Connector is set up (scenesetusbcomplete.c) ---- */

/* Tells that the USB Connector accepted the console. */
void DWCi_SceneSetUsbComplete(void) {
    gDwcUtilUsbDoneFrames = 0;
    target_0223acbc(); /* scenesetusbcomplete_initGraphics */
    DWCi_HLlLoad(8);
    /* "Nintendo Wi-Fi USB Connector setup is complete." */
    DWCi_CMNlMsgDraw(41);
    DWCi_SNDlPlay(DWC_UTIL_SOUND_SUCCESS);
    DWCi_ChangeScene(scenesetusbcomplete_procInit);
}

/* Loads the background of the page. */
void scenesetusbcomplete_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_xb4Multi_nsc_l_0225169c, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* ---- "Insert the Nintendo Wi-Fi USB Connector" (scenesetusbready.c) ---- */

/* Tells the player to insert the USB Connector. */
void DWCi_SceneSetUsbReady(void) {
    gDwcUtilUsbReadyConfirmed = 0;
    target_0223aed8(); /* scenesetusbready_initGraphics */
    DWCi_HLlLoad(8);
    /* "The Nintendo Wi-Fi Connector, sold separately, must be set up on your computer ..." */
    DWCi_COMMENTlDispEx(56, -1, 0);
    DWCi_CMNlStep(1);
    /* "Install your Nintendo Wi-Fi USB Connector software and then insert the Nintendo ..." */
    DWCi_CMNlMsgDraw(39);
    DWCi_ChangeScene(scenesetusbready_procInit);
}

/* Loads the background of the page. */
void scenesetusbready_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jbBgStep2_ncg_l_022516b0, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_ybBgStep2_ncl_l_022516c8, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_xb3Multi_nsc_l, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void scenesetusbready_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(6);
    DWCi_ChangeScene(scenesetusbready_procInit2);
}
