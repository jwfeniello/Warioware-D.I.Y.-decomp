/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetWepKey ov030_0220d6a8_usa_stack
#define MI_CpuCopy8 target_020956d8
#define DWCi_AC_GetNintendoShopWepKey target_0220ed10
#define DWCi_AC_GetNintendoUSBWepKey target_0220eda8
/* NAMES END */
#include "wwdiy/dwc_core.h"

void MI_CpuCopy8();
void DWCi_AC_GetNintendoShopWepKey();
void DWCi_AC_GetNintendoUSBWepKey();

/* Gets the WEP key for a kind of access point: out of the DS's setting, or
 * made from the SSID of Nintendo's own. Returns 0 if there is none. */
s32 GetWepKey(void *work, u32 type, AcWepKey *key) {
#define SEARCH ((AcSearchWork *) work)
#define SETTING ((AcUserSetting *) work)   /* work moves on to the setting */
    switch (type) {
    case AC_TARGET_USER3:
        work = (u8 *) work + sizeof(AcUserSetting);

    case AC_TARGET_USER2:
        work = (u8 *) work + sizeof(AcUserSetting);

    case AC_TARGET_USER1:
        key->mode = SETTING->wepMode;
        MI_CpuCopy8(SETTING->wepKey, key->key, 0x10);
        break;
    case AC_TARGET_USER3_AOSS:
        work = (u8 *) work + sizeof(AcUserSetting);

    case AC_TARGET_USER2_AOSS:
        work = (u8 *) work + sizeof(AcUserSetting);

    case AC_TARGET_USER1_AOSS:
        key->mode = 1;
        MI_CpuCopy8(SETTING->aossWepKey, key->key, 5);
        break;
    case AC_TARGET_NWCUSBAP:
        key->mode = 2;
        DWCi_AC_GetNintendoUSBWepKey((SEARCH->candidateNo * 0xC0) + (s32) SEARCH->beacons[0].ssid, key->key);
        break;
    case AC_TARGET_NDWCSHAP:
        key->mode = 2;
        DWCi_AC_GetNintendoShopWepKey((SEARCH->candidateNo * 0xC0) + (s32) SEARCH->beacons[0].ssid, key->key);
        break;
    case AC_TARGET_FREESPOT:
    case AC_TARGET_WAYPORT:
        break;
    }
    if (key->mode != 0) {
        return 1;
    }
    return 0;
}
