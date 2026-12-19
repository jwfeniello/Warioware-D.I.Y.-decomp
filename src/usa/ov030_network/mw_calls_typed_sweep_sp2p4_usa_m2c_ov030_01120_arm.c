/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilApSearch_CheckScan ov030_02238b6c_usa_m2c_sweep_sp2p4_natural
#define gDwcUtilSearchPage target_02255768
#define scenesetsearch_procError target_02238e24
#define DWCi_SNDlPlay target_0223d1e0
#define DWCi_ChangeScene target_0222de28
#define DWCUtilApSearch_DisableButtons target_02238ce8
#define DWCi_WINlInitEx target_0223e494
#define DWCi_BTNlDisable target_02229820
#define DWCi_SNDlStop target_0223d248
#define DWCi_SEARCHlGetApInfo target_0223c2ec
/* NAMES END */
#include "wwdiy/dwc_util.h"

void DWCUtilApSearch_DisableButtons(void);
void scenesetsearch_procError(void);

/* Searches for 300 frames, then looks at what was found: shows the list, or
 * says that there is nothing, or nothing the console can use. */
void DWCUtilApSearch_CheckScan(void) {
    DwcUtilAccessPoint *entries;
    s32 count;
    s32 unusable;
    DwcUtilAccessPoint *entry;

    gDwcUtilSearchPage.frames++;
    if (gDwcUtilSearchPage.frames < 300) {
        return;
    }
    DWCi_SNDlStop();
    count = DWCi_SEARCHlGetApInfo(&entries);
    if (count == 0) {
        gDwcUtilSearchPage.result = DWC_UTIL_SEARCH_NOTHING;
        /* "No access point in range. Move within range. ..." */
        DWCi_WINlInitEx(15, 1, 1, -1, 0);
        DWCi_SNDlPlay(DWC_UTIL_SOUND_FAILURE);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetsearch_procError);
        return;
    }
    unusable = 0;
    if (count > 0) {
        entry = entries;
        do {
            if (entry->security != DWC_UTIL_SECURITY_OTHER) {
                break;
            }
            unusable += 1;
            entry += 1;
        } while (unusable < count);
    }
    if (unusable == count) {
        gDwcUtilSearchPage.result = DWC_UTIL_SEARCH_NONE_USABLE;
        /* "The access point's security settings are not supported by the Nintendo DS. ..." */
        DWCi_WINlInitEx(14, 1, 1, -1, 0);
        DWCi_SNDlPlay(DWC_UTIL_SOUND_FAILURE);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetsearch_procError);
        return;
    }
    gDwcUtilSearchPage.result = DWC_UTIL_SEARCH_FOUND;
    DWCi_SNDlPlay(DWC_UTIL_SOUND_FOUND);
    DWCi_ChangeScene(DWCUtilApSearch_DisableButtons);
}
