#include "wwdiy/dwc_util.h"

extern DwcUtilSelectAp *scenesetselectap_endScene2_bss_02255770;   /* gDwcUtilSelectApPage.page */
/* The sprites are deleted with the address still in r0, so without an
 * argument here. */
void DWCi_CELLlDelete();                                /* DWCi_CELLlDelete */

extern const char str_char_ybObjMain_ncl_l_022515d4[];

/* Once it is faded out: frees the page, then starts the ways to connect for
 * an unused connection, the list of settings for one in use, the USB
 * Connector page, or the menu. */
void scenesetselectap_endScene2(void) {
    u32 i;

    if (DWCi_EFFlCheck(DWC_UTIL_SUB) || DWCi_EFFlCheck(DWC_UTIL_MAIN)) {
        return;
    }
    if (!DWCi_STEPlIsEnd()) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if (gDwcUtilSelectApPage.page->buttons[i] != NULL) {
            DWCi_CELLlDelete();
        }
    }
    for (i = 0; i < 3; i++) {
        if (gDwcUtilSelectApPage.page->eraseButtons[i] != NULL) {
            DWCi_CELLlDelete();
        }
    }
    DWCi_FOCUSlDelete();
    DWCi_COMMENTlDelete();
    DWCi_ARClRelease(gDwcUtilSelectApPage.page->palette);
    DWCi_CMNlLoadResource(str_char_ybObjMain_ncl_l_022515d4, GX_LoadOBJPltt);
    DWCi_GXlInvisible(DWC_UTIL_SUB, DWC_UTIL_BG0);
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_MENU_LAYERS);
    if (gDwcUtilSelectApPage.page->end == DWC_UTIL_SELECT_AP_BACK) {
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneMenu);
    } else {
        switch (gDwcUtilSelectApPage.focus) {
        default:
            break;
        case 0:
        case 1:
        case 2:
            DWCi_SetParam_(2, 0);
            if (DWCi_SETTINGlGet()->setType == DWC_UTIL_SET_TYPE_UNUSED) {
                DWCi_ChangeScene(DWCi_SceneSetSelectWay);
            } else {
                DWCi_SetParam2_(0, 0);
                DWCi_SetListReturn(0);
                DWCi_ChangeScene(DWCUtilAddressSettings_Init);
            }
            break;
        case DWC_UTIL_USB_BUTTON:
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene(DWCi_SceneSetUsbReady);
            break;
        }
    }
    DWCi_HEAPlFree_(&scenesetselectap_endScene2_bss_02255770);
}
