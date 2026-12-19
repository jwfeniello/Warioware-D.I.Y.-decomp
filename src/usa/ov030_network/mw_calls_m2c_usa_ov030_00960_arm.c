/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaplist_procInit1 ov030_02232448_usa_m2c
#define scenesetaplist_endScene1 ov030_02232ab0_usa_m2c
#define scenesetaplist_taskVBlank ov030_022331d8_usa_m2c
#define scenesetaplist_scrollUp ov030_022333cc_usa_m2c
#define scenesetaplist_scrollDown ov030_02233440_usa_m2c
#define scenesetedit32_initGraphics ov030_0223367c_usa_m2c
#define gDwcUtilApListPage target_02255738
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_EFFlCheck target_022429bc
#define FX_ModS32 target_0208f824
#define str_char_ybObjKb_ncl_l_022512f4 target_022512f4
#define str_char_jbBgStep3_ncg_l_02251308 target_02251308
#define str_char_ybBgStep3_ncl_l_02251320 target_02251320
#define str_char_xb4Edit_nsc_l target_02251338
#define scenesetaplist_procInit2 target_02232484
#define scenesetaplist_endScene2 target_02232b20
#define scenesetaplist_taskUp target_02233084
#define scenesetaplist_taskDown target_02233140
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_TSKlForm target_02244b80
#define DWCi_CMNlButton target_02229ef0
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlDisable target_02229820
#define GX_LoadOBJPltt target_020918d8
#define GX_LoadBG2Char target_02091e44
#define GX_LoadBGPltt target_0209182c
#define GX_LoadBG2Scr target_02091c04
/* NAMES END */
#include "wwdiy/dwc_util.h"

int FX_ModS32(int dividend, int divisor);

extern const char str_char_ybObjKb_ncl_l_022512f4[];
extern const char str_char_jbBgStep3_ncg_l_02251308[];
extern const char str_char_ybBgStep3_ncl_l_02251320[];
extern const char str_char_xb4Edit_nsc_l[];

void scenesetaplist_procInit2(void);
void scenesetaplist_endScene2(void);
void scenesetaplist_taskUp(void);
void scenesetaplist_taskDown(void);

/* ---- The access points found (scenesetaplist.c) ---- */

/* Once it is faded in, brings in the buttons. */
void scenesetaplist_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenesetaplist_procInit2);
}

/* Fades the page out; the buttons go too when an access point was chosen. */
void scenesetaplist_endScene1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB)) {
        return;
    }
    if (gDwcUtilApListPage.list->confirmed != 0) {
        DWCi_BTNlEnd();
    } else {
        DWCi_BTNlDisable();
    }
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_SUB, DWC_UTIL_BG0, DWC_UTIL_FADE_FRAMES);
    DWCi_EFFlFade(DWC_UTIL_FADE_TO_WHITE, DWC_UTIL_MAIN, DWC_UTIL_LIST_LAYERS, DWC_UTIL_FADE_FRAMES);
    DWCi_ChangeScene(scenesetaplist_endScene2);
}

/* Task of the vertical blank: scrolls the background with the list. */
void scenesetaplist_taskVBlank(void) {
    s32 offset;

    if (gDwcUtilApListPage.list->moved == 0) {
        return;
    }
    offset = 0x01FF0000 & ((FX_ModS32(gDwcUtilApListPage.scroll, DWC_UTIL_AP_ROW_HEIGHT) - 50) << 16);
    DWC_UTIL_MAIN_BG0OFS = offset;
    DWC_UTIL_MAIN_BG2OFS = offset;
    gDwcUtilApListPage.list->moved = 0;
}

/* Scrolls one row up, or plays the sound of the end once for a press. */
void scenesetaplist_scrollUp(void) {
    if (gDwcUtilApListPage.scroll == 0) {
        if (gDwcUtilApListPage.list->atEnd != 0) {
            return;
        }
        DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
        gDwcUtilApListPage.list->atEnd = 1;
        return;
    }
    DWCi_SNDlPlay(DWC_UTIL_SOUND_SCROLL);
    gDwcUtilApListPage.list->scrollTask = DWCi_TSKlForm(DWC_UTIL_TASKS_FRAME, scenesetaplist_taskUp, NULL,
                                                        DWC_UTIL_TASK_PRIORITY);
}

/* Scrolls one row down, or plays the sound of the end once for a press. */
void scenesetaplist_scrollDown(void) {
    if ((gDwcUtilApListPage.scroll == gDwcUtilApListPage.list->scrollMax) ||
        ((u32)gDwcUtilApListPage.list->count <= 4)) {
        if (gDwcUtilApListPage.list->atEnd != 0) {
            return;
        }
        DWCi_SNDlPlay(DWC_UTIL_SOUND_REFUSE);
        gDwcUtilApListPage.list->atEnd = 1;
        return;
    }
    DWCi_SNDlPlay(DWC_UTIL_SOUND_SCROLL);
    gDwcUtilApListPage.list->scrollTask = DWCi_TSKlForm(DWC_UTIL_TASKS_FRAME, scenesetaplist_taskDown, NULL,
                                                        DWC_UTIL_TASK_PRIORITY);
}

/* ---- Entering the SSID or the WEP key (scenesetedit32.c) ---- */

/* Loads the graphics of the page, with the palette of the keys. */
void scenesetedit32_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_ybObjKb_ncl_l_022512f4, GX_LoadOBJPltt);
    DWCi_CMNlLoadResource(str_char_jbBgStep3_ncg_l_02251308, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_ybBgStep3_ncl_l_02251320, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_xb4Edit_nsc_l, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 2);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}
