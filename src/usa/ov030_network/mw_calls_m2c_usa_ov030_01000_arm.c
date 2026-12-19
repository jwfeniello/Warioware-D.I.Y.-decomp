/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetedit32_procError1 ov030_02234044_usa_m2c
#define sceneseteditaddress_initGraphics ov030_022341fc_usa_m2c
#define sceneseteditaddress_procInit1 ov030_0223430c_usa_m2c
#define sceneseteditaddress_procError1 ov030_02234d0c_usa_m2c
#define sceneseterror_initGraphics ov030_02234d6c_usa_m2c
#define sceneseterror_procInit1 ov030_02235194_usa_m2c
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlCheck target_022429bc
#define DWCUtilAddressEdit_IsNumberFull target_022346d8
#define str_char_ybObjKb_ncl_l_02251368 target_02251368
#define str_char_jbBgStep3_ncg_l_0225137c target_0225137c
#define str_char_ybBgStep3_ncl_l_02251394 target_02251394
#define str_char_xb4EditAddr_nsc_l target_022513ac
#define str_char_jb4Error_nsc_l target_022513dc
#define scenesetedit32_procInit1 target_0223378c
#define sceneseteditaddress_procInit2 target_02234398
#define sceneseterror_procInit2 target_022351d0
#define DWCi_WINlIsInit target_0223e818
#define GX_LoadBG2Scr target_02091c04
#define gDwcUtilAddressEntry target_02255744
#define DWCi_KB10lSetShift target_0222c5e8
#define gDwcUtilTextEntry target_02255740
#define GX_LoadOBJPltt target_020918d8
#define GX_LoadBG2Char target_02091e44
#define GX_LoadBGPltt target_0209182c
#define DWCi_KB10lInit target_0222c23c
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_KB10lSetErase target_0222c5c0
#define DWCi_KB10lSetInput target_0222c5d4
#define DWCi_CMNlButton target_02229ef0
/* NAMES END */
#include "wwdiy/dwc_util.h"

int DWCUtilAddressEdit_IsNumberFull(int character);

extern const char str_char_ybObjKb_ncl_l_02251368[];
extern const char str_char_jbBgStep3_ncg_l_0225137c[];
extern const char str_char_ybBgStep3_ncl_l_02251394[];
extern const char str_char_xb4EditAddr_nsc_l[];
extern const char str_char_jb4Error_nsc_l[];

void scenesetedit32_procInit1(void);
void target_0223430c(void); /* sceneseteditaddress_procInit1, below */
void sceneseteditaddress_procInit2(void);
void sceneseterror_procInit2(void);

/* ---- Entering the SSID or the WEP key (scenesetedit32.c) ---- */

/* The window is gone: back to the keyboard, with the caret. */
void scenesetedit32_procError1(void) {
    DwcUtilSprite *caret;

    if (DWCi_WINlIsInit()) {
        return;
    }
    caret = gDwcUtilTextEntry->caret;
    caret->position &= DWC_UTIL_SPRITE_SHOWN;
    DWCi_ChangeScene(scenesetedit32_procInit1);
}

/* ---- Entering an address (sceneseteditaddress.c) ---- */

/* Loads the graphics of the page, with the palette of the keys. */
void sceneseteditaddress_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_ybObjKb_ncl_l_02251368, GX_LoadOBJPltt);
    DWCi_CMNlLoadResource(str_char_jbBgStep3_ncg_l_0225137c, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_ybBgStep3_ncl_l_02251394, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_xb4EditAddr_nsc_l, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 2);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the number pad. The left arrow does not
 * work in the first number, nor the digits when the number is full. */
void sceneseteditaddress_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_KB10lInit();
    DWCi_SNDlPlay(DWC_UTIL_SOUND_KEYBOARD_OPEN);
    if (gDwcUtilAddressEntry->group == 0) {
        DWCi_KB10lSetErase(0);
        DWCi_KB10lSetShift(0);
    } else {
        if (DWCUtilAddressEdit_IsNumberFull(26)) {
            DWCi_KB10lSetInput(0);
        }
        DWCi_KB10lSetShift(0);
    }
    DWCi_ChangeScene(sceneseteditaddress_procInit2);
}

/* The window is gone: back to the number pad, with the caret. */
void sceneseteditaddress_procError1(void) {
    DwcUtilSprite *caret;

    if (DWCi_WINlIsInit()) {
        return;
    }
    caret = gDwcUtilAddressEntry->caret;
    caret->position &= DWC_UTIL_SPRITE_SHOWN;
    DWCi_ChangeScene(target_0223430c); /* sceneseteditaddress_procInit1 */
}

/* ---- The test failed (sceneseterror.c) ---- */

/* Loads the background of the page. */
void sceneseterror_initGraphics(void) {
    DWCi_CMNlLoadResource(str_char_jb4Error_nsc_l, GX_LoadBG2Scr);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}

/* Once it is faded in, brings in the buttons. */
void sceneseterror_procInit1(void) {
    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    DWCi_CMNlButton(4);
    DWCi_ChangeScene(sceneseterror_procInit2);
}
