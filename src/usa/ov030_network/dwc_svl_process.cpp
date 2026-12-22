#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/ov030_network.h"

extern "C" {
extern SvlWork *gSvlWork;
int DWCi_Svl_ParseHttp();
void DWC_Http_Destroy(HttpWork *);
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
