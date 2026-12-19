/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeSOCConfig ov030_0220eae8_usa_typed
#define ConvAddress target_0220eba8
#define ConvNetMask target_0220ebfc
#define DWCi_ConvConnectAPType target_0220cb6c
#define MI_CpuCopy8 target_020956d8
#define MakeSOCConfig_data_0224bc74 target_0224bc74
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern int ConvAddress();
extern int ConvNetMask();
extern unsigned char DWCi_ConvConnectAPType();
extern void MI_CpuCopy8();
extern AcSocConfig MakeSOCConfig_data_0224bc74;   /* the defaults */

/* The socket library's options: the setting's fixed address, if it has
 * one, else DHCP. */
void MakeSOCConfig(AcControl *control, AcSearchWork *search, AcSocConfig *config, int unused)
{
  unsigned int type;
  AcUserSetting *setting;

  MI_CpuCopy8(&MakeSOCConfig_data_0224bc74, config, 0x58u, unused);
  config->alloc = control->alloc;
  config->release = control->release;
  type = search->connectType;
  if ( type < AC_TARGET_NWCUSBAP )
  {
    setting = &search->settings[DWCi_ConvConnectAPType(type)];
    if ( setting->address[0] != 0 )
    {
      config->useDhcp = 0;
      config->address = ConvAddress(setting->address);
      config->netmask = ConvNetMask(setting->maskBits);
      config->gateway = ConvAddress(setting->gateway);
      config->dns1 = ConvAddress(setting->dns1);
      config->dns2 = ConvAddress(setting->dns2);
    }
    else
    {
      config->useDhcp = 1;
      config->address = 0;
      config->netmask = 0;
      config->gateway = 0;
      config->dns1 = 0;
      config->dns2 = 0;
    }
  }
}
