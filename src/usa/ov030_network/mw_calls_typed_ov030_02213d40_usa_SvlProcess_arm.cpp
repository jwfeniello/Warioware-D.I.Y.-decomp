/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Svl_Process ov030_02213d40_usa_SvlProcess
#define gSvlWork target_022527f8
#define DWC_Http_Destroy target_02211974
#define OS_IsThreadTerminated target_02093410
#define DWCi_Svl_ParseHttp target_02213e14
#define DWCi_SetError target_02215b6c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
extern SvlWork *gSvlWork;
int OS_IsThreadTerminated(u8 *);
int DWCi_Svl_ParseHttp();
void DWC_Http_Destroy(HttpWork *);
void DWCi_SetError(int, int);
}

/* The state of the token request, SVL_STATE_*; reads the answer when the
 * HTTP thread has ended. */
extern "C" int DWC_Svl_Process() {
  if (!gSvlWork)
    return SVL_STATE_NONE;
  if (!THREAD_ID(gSvlWork->http.thread))
    return SVL_STATE_IDLE;
  if (OS_IsThreadTerminated(gSvlWork->http.thread) == 1) {
    int httpError = gSvlWork->http.error;
    switch (httpError) {
    case HTTP_FINISHED:
      if (!DWCi_Svl_ParseHttp()) {
        DWC_Http_Destroy(&gSvlWork->http);
        return SVL_STATE_ERROR;
      }
      DWC_Http_Destroy(&gSvlWork->http);
      return SVL_STATE_DONE;
    case HTTP_ERROR_ABORTED:
      DWC_Http_Destroy(&gSvlWork->http);
      return SVL_STATE_ABORTED;
    default:
      DWC_Http_Destroy(&gSvlWork->http);
      DWCi_SetError(17, -24101);
      return SVL_STATE_ERROR;
    }
  }
  return SVL_STATE_RUNNING;
}
