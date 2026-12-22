#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"

void CPS_Resolve();
extern Netcheck gNetcheck;

void DWCi_Netcheck_SetError(s32 error) {
    OS_LockMutex(gNetcheck.work->mutex);
    gNetcheck.work->error = error;
    OS_UnlockMutex(gNetcheck.work->mutex);
}

/* Looks the request's host up. */
void DWCi_Http_Resolve(HttpWork *http) {
    CPS_Resolve(http->host);
}
