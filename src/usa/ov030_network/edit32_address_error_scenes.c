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
