/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesettest_endScene2 ov030_0223a648_usa_m2c_consensus_sweep_sp2p4_byte
#define DWCi_BACKUPlGetWifi target_02214f1c
#define MI_CpuCopy8 target_020956d8
#define DWC_AC_Destroy target_0220c66c
#define gDwcUtilTestPage target_0225577c
#define DWCi_SetParam_ target_0222de38
#define DWCi_ChangeScene target_0222de28
#define DWCi_SETTINGlGetMemMap target_0223cddc
#define DWCi_ANIMElEnd target_02229564
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_GXlInvisible target_02243524
#define DWCi_SceneSetError target_02234d50
#define DWCi_SceneSetTestComplete target_0223a7b4
/* NAMES END */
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
