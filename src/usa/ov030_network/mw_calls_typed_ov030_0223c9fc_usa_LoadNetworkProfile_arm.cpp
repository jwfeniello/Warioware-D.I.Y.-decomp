/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SETTINGlSetSetting ov030_0223c9fc_usa_LoadNetworkProfile
#define gDwcUtilSettings target_022557a8
#define memcmp target_020a8d1c
#define gDwcUtilNoAddress target_0224ee94
#define DWCi_BACKUPlConvMaskAddr target_02214714
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Starts editing saved connection `index`: an address of 0.0.0.0 means
 * "obtained automatically", also for the DNS servers. */
extern "C" void DWCi_SETTINGlSetSetting(int index)
{
    SettingWork *work = gDwcUtilSettings;
    ApSetting *slot = &work->saved[index].setting;
    *(ApSettingBytes *)&work->edit = *(ApSettingBytes *)slot;
    work->index = index;
    if (memcmp(slot->ip, gDwcUtilNoAddress, 4))
        gDwcUtilSettings->autoAddress = 0;
    else
        gDwcUtilSettings->autoAddress = 1;
    if (memcmp(slot->dnsPrimary, gDwcUtilNoAddress, 4) ||
        memcmp(slot->dnsSecondary, gDwcUtilNoAddress, 4))
        gDwcUtilSettings->autoDns = 0;
    else
        gDwcUtilSettings->autoDns = 1;
    DWCi_BACKUPlConvMaskAddr(slot->netmaskLength, gDwcUtilSettings->netmask);
}
