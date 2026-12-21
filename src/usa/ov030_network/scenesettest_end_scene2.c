#include "wwdiy/dwc_util.h"

int DWC_AC_Destroy(void);
const void *DWCi_BACKUPlGetWifi(void);                     /* the Wi-Fi ID of the console */
void MI_CpuCopy8(const void *source, void *target, u32 size);

/* Once the connection is closed: notes the console's Wi-Fi ID in both
 * places, and tells the result. */
void scenesettest_endScene2(void) {
    DwcUtilSettings *settings;

    settings = DWCi_SETTINGlGetMemMap();
    if (gDwcUtilTestPage.started != 0 && DWC_AC_Destroy() == 0) {
        return;
    }
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), settings->pages[0].wifiId, sizeof(settings->pages[0].wifiId));
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), settings->pages[1].wifiId, sizeof(settings->pages[1].wifiId));
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(DWC_UTIL_MAIN);
    DWCi_GXlInvisible(DWC_UTIL_MAIN, DWC_UTIL_PAGE_LAYERS);
    if (gDwcUtilTestPage.connected == 0) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetError);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_ChangeScene(DWCi_SceneSetTestComplete);
}
