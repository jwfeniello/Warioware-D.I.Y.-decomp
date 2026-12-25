#include "wwdiy/dwc_core.h"

u8 DWCi_ConvConnectAPType(u8 type);
u32 ConvAddress(const u8 *address);
void SOC_SetResolver(const u32 *dns1, const u32 *dns2);   /* sets the name servers */

/* Uses the setting's own name servers with an address from DHCP. */
void CheckSetDNS(AcSearchWork *search)
{
    AcUserSetting *setting;
    u32 dns1;
    u32 dns2;
    int sum;

    if (search->connectType < AC_TARGET_NWCUSBAP)
        setting = &search->settings[DWCi_ConvConnectAPType(search->connectType)];
    else
        return;
    sum = setting->dns1[0] + setting->dns1[1] + setting->dns1[2] + setting->dns1[3];
    if (setting->address[0] != 0 || sum == 0)
        return;
    dns1 = ConvAddress(setting->dns1);
    dns2 = ConvAddress(setting->dns2);
    SOC_SetResolver(&dns1, &dns2);
}
