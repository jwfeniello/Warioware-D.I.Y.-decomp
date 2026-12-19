/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchChannelAsync ov030_0220e770_usa_ghidra
#define gWcmChannelOptions target_0224bc40
#define WCM_SearchAsync target_02084f54
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern u32 gWcmChannelOptions[];
extern void WCM_SearchAsync();

/* Starts a scan of one channel (0-12). */
void SearchChannelAsync(const u8 *bssid,const u8 *ssid,int channel,int options)
{
  if (0xc < channel) {
    channel = 0xc;
  }
  WCM_SearchAsync(bssid,ssid,options | gWcmChannelOptions[channel]);
  return;
}
