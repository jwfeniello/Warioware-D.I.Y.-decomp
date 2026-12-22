#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/ov030_network.h"

extern int DWC_AC_ProcessGetWDSInfo();
extern InetState gInet;
extern void DWCi_WdsScan_Stop();
extern void DWC_AC_CleanupGetWDSInfo();

/* DWC_CleanupInet without waiting: to be called until it returns 1. */
int DWC_CleanupInetAsync()
{
  int state;
  int hotspotSearch;
  int result;

  if ( gInet.control == 0 )
    return 1;
  state = gInet.control->state;
  if ( state == INET_STATE_FATAL_ERROR )
    return 1;
  if ( state == INET_STATE_IDLE )
  {
    hotspotSearch = gInet.control->hotspotSearch;
    if ( hotspotSearch == INET_HOTSPOT_SEARCHING )
    {
      DWCi_WdsScan_Stop();
      gInet.control->hotspotSearch = INET_HOTSPOT_STOPPING;
      return 0;
    }
    if ( hotspotSearch == INET_HOTSPOT_STOPPING )
    {
      result = DWC_AC_ProcessGetWDSInfo();
      if ( result == 1 )
        return 0;
      if ( (unsigned int)(result - 2) <= 2 )
        DWC_AC_CleanupGetWDSInfo();
    }
    gInet.control = 0;
    return 1;
  }
  else
  {
    gInet.control->state = INET_STATE_DISCONNECTING;
    if ( DWC_AC_Destroy() != 0 )
    {
      gInet.control = 0;
      return 1;
    }
    else
    {
      return 0;
    }
  }
}
