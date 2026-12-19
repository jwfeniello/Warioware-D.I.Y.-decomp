/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetselectap_endScene2 ov030_022394ac_usa_m2c_sweep_sp2p4_natural_s
#define gDwcUtilSelectApPage target_0225576c
#define DWCi_CELLlDelete target_02242388
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetParam_ target_0222de38
#define scenesetselectap_endScene2_bss_02255770 target_02255770
#define str_char_ybObjMain_ncl_l_022515d4 target_022515d4
#define DWCi_EFFlCheck target_022429bc
#define DWCi_GXlInvisible target_02243524
#define DWCi_STEPlIsEnd target_0223dcf0
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_FOCUSlDelete target_0222a254
#define DWCi_COMMENTlDelete target_02229dc8
#define DWCi_ARClRelease target_02242078
#define DWCi_CMNlLoadResource target_02229e60
#define GX_LoadOBJPltt target_020918d8
#define DWCi_SceneMenu target_0222e98c
#define DWCi_SETTINGlGet target_0223c5d8
#define DWCi_SceneSetSelectWay target_02239bb0
#define DWCi_SetParam2_ target_0222de74
#define DWCi_SetListReturn target_02237858
#define DWCUtilAddressSettings_Init target_0223538c
#define DWCi_SceneSetUsbReady target_0223ae88
#define DWCi_HEAPlFree_ target_022438d8
/* NAMES END */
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
