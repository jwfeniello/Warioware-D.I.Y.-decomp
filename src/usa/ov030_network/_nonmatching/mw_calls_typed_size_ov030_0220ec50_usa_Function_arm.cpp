/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckSetDNS ov030_0220ec50_usa_Function
#define ConvAddress target_0220eba8
#define DWCi_ConvConnectAPType target_0220cb6c
#define SOC_SetResolver target_0207a9a8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
s32 DWCi_ConvConnectAPType(void);
s32 ConvAddress(u8 *);
s32 SOC_SetResolver(s32 *dns1, s32 *dns2);   /* sets the name servers */
}

/* Uses the setting's own name servers with an address from DHCP. */
extern "C" s32 CheckSetDNS(AcSearchWork *search)
{
    s32 dns[2];
    AcUserSetting *setting;
    s32 sum;

    if (search->connectType >= AC_TARGET_NWCUSBAP)
        return search->connectType;
    setting = &search->settings[DWCi_ConvConnectAPType()];
    sum = setting->dns1[0] + setting->dns1[1] + setting->dns1[2] + setting->dns1[3];
    if (setting->address[0] != 0)
        return sum;
    if (sum == 0)
        return 0;
    dns[1] = ConvAddress(setting->dns1);
    dns[0] = ConvAddress(setting->dns2);
    return SOC_SetResolver(&dns[1], &dns[0]);
}
