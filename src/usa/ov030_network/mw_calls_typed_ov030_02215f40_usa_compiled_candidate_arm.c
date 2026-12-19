/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_ProcessInet ov030_02215f40_usa_compiled_candidate
#define gInet target_02252850
#define DWC_AC_CleanupGetWDSInfo target_0220fc74
#define WCM_GetPhase target_020856c0
#define DWC_AC_Process target_0220c4a8
#define DWC_AC_ProcessGetWDSInfo target_0220f920
#define DWC_DebugConnectInetExAsync target_02215e8c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern int WCM_GetPhase();
extern int DWC_AC_Process();
extern int DWC_AC_ProcessGetWDSInfo();
extern InetState gInet;
extern void DWC_AC_CleanupGetWDSInfo();
extern void DWC_DebugConnectInetExAsync();

/* To be called each frame while connecting: runs the search for a hotspot's
 * beacon, or auto-connect, and notices when the connection is lost. */
int DWC_ProcessInet()
{
  int unset1;                  /* passed on, but never given a value */
  int unset2;
  int result;
  InetControl *control;

  result = (int)&gInet;
  control = gInet.control;
  if ( gInet.control != 0 )
  {
    result = gInet.control->hotspotSearch;
    switch ( result )
    {
      case INET_HOTSPOT_SEARCHING:
        gInet.control->acResult = 0;
        result = DWC_AC_ProcessGetWDSInfo(0, control, unset1, unset2);
        gInet.control->hotspotSearch = result;
        break;
      case INET_HOTSPOT_FOUND:
        DWC_AC_CleanupGetWDSInfo();
        DWC_DebugConnectInetExAsync(
          gInet.control->hotspot.ssid,
          gInet.control->hotspot.wepKey,
          gInet.control->hotspot.wepMode,
          gInet.control->hotspot.spotInfo,
          8);
        result = (int)gInet.control;
        gInet.control->hotspotSearch = INET_HOTSPOT_NONE;
        break;
      case INET_HOTSPOT_FAILED:
        DWC_AC_CleanupGetWDSInfo();
        gInet.control->acResult = -1;
        result = (int)gInet.control;
        gInet.control->hotspotTried = 1;
        break;
      case INET_HOTSPOT_ENDED:
      case INET_HOTSPOT_STOPPING:
        return result;
      default:
        result = gInet.control->state;
        if ( result == INET_STATE_OPERATING )
        {
          result = DWC_AC_Process();
          gInet.control->acResult = result;
        }
        else if ( result == INET_STATE_CONNECTED )
        {
          result = gInet.control->online;
          if ( gInet.control->online != 0 )
          {
            result = WCM_GetPhase();
            if ( result != 9 )
            {
              gInet.control->online = 0;
              result = (int)gInet.control;
              gInet.control->state = INET_STATE_DISCONNECTED;
            }
          }
        }
        break;
    }
  }
  return result;
}
