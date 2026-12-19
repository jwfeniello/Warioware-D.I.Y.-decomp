/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilAddressSettings_SetAutoAddress ov030_02235cf4_usa_m2c_sweep_sp2p4_natural
#define DWCUtilAddressSettings_IsItemEnabled ov030_02236704_usa_m2c_sweep_sp2p4_natural
#define scenesetlist_taskPushCount ov030_02237640_usa_m2c_sweep_sp2p4_natural
#define gDwcUtilSettingsList target_0225574c
#define DWCUtilAddressSettings_DrawRows target_02236354
#define DWCi_SETTINGlGet target_0223c5d8
#define DWCi_SETTINGlSetIpAuto target_0223c5ec
#define DWCi_SETTINGlSetDnsAuto target_0223c600
/* NAMES END */
#include "wwdiy/dwc_util.h"

void DWCUtilAddressSettings_DrawRows(void);

/* ---- The list of settings (scenesetlist.c) ---- */

/* Answers "obtain the IP address automatically". Without it the DNS servers
 * cannot be found automatically either; their answer comes back with it. */
void DWCUtilAddressSettings_SetAutoAddress(s32 automatic) {
    s8 autoDns;
    DwcUtilSettingsEdit *settings;

    settings = DWCi_SETTINGlGet();
    if (settings->autoIp == automatic) {
        return;
    }
    if (automatic != 0) {
        if (gDwcUtilSettingsList.list->savedAutoDns != 0) {
            autoDns = 1;
        } else {
            autoDns = 0;
        }
    } else {
        autoDns = 0;
        gDwcUtilSettingsList.list->savedAutoDns = settings->autoDns;
    }
    DWCi_SETTINGlSetIpAuto(automatic);
    DWCi_SETTINGlSetDnsAuto(autoDns);
    DWCUtilAddressSettings_DrawRows();
}

/* Whether a row can be changed: not the SSID and key of a button setup, nor
 * what is obtained automatically. */
s32 DWCUtilAddressSettings_IsItemEnabled(u32 item) {
    s32 enabled;
    DwcUtilSettingsEdit *settings;

    settings = DWCi_SETTINGlGet();
    enabled = 1;
    switch (item) {
    default:
        break;
    case DWC_UTIL_ITEM_AUTO_DNS:
        if (settings->autoIp == 0) {
            enabled = 0;
        }
        break;
    case DWC_UTIL_ITEM_SSID:
    case DWC_UTIL_ITEM_KEY:
        if ((u8)(settings->setType + 0xFF) <= 1) {     /* 1 or 2 */
            enabled = 0;
        }
        break;
    case DWC_UTIL_ITEM_IP:
    case DWC_UTIL_ITEM_NET_MASK:
    case DWC_UTIL_ITEM_GATEWAY:
        if (settings->autoIp != 0) {
            enabled = 0;
        }
        break;
    case DWC_UTIL_ITEM_DNS1:
    case DWC_UTIL_ITEM_DNS2:
        if (settings->autoDns != 0) {
            enabled = 0;
        }
        break;
    }
    return enabled;
}

/* Task: lets the yes/no answers go dark again after a touch. */
void scenesetlist_taskPushCount(void) {
    s32 i;

    i = 0;
    do {
        if (gDwcUtilSettingsList.list->litFrames[i] != 0) {
            gDwcUtilSettingsList.list->litFrames[i]--;
            if (gDwcUtilSettingsList.list->litFrames[i] == 0) {
                DWCUtilAddressSettings_DrawRows();
            }
        }
        i += 1;
    } while (i < 4);
}
