/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Netcheck_SetError ov030_02213794_usa_m2c
#define DWCi_Http_Resolve ov030_0221155c_usa_m2c
#define gNetcheck target_02252768
#define CPS_Resolve target_0207fa58
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
/* NAMES END */
#include "wwdiy/dwc_core.h"

void CPS_Resolve();
void OS_LockMutex();
void OS_UnlockMutex();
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
