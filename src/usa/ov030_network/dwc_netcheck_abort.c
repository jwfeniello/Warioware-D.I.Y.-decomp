#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"

void DWC_Auth_Abort();
extern s32 DWC_Http_Abort();
extern Netcheck gNetcheck;

/* Stops the connection test and waits for its thread; its code is then -7. */
void DWC_Netcheck_Abort(void) {
    if (gNetcheck.work == NULL) {
        return;
    }
    if (gNetcheck.http != 0) {
        DWC_Http_Abort();
    }
    DWC_Auth_Abort();
    if (THREAD_ID(gNetcheck.work->thread) != 0) {
        OS_JoinThread(gNetcheck.work->thread);
    }
    gNetcheck.work->returnCode = -7;
}
