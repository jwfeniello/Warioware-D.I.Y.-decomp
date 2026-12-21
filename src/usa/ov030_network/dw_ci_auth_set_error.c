#include "wwdiy/dwc_core.h"

void OS_LockMutex();
void OS_UnlockMutex();
extern DwcAuth gDwcAuth;

void DWCi_Auth_SetError(s32 error) {
    OS_LockMutex(gDwcAuth.work->mutex);
    gDwcAuth.work->error = error;
    OS_UnlockMutex(gDwcAuth.work->mutex);
}
