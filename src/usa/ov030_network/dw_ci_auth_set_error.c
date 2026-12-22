#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern DwcAuth gDwcAuth;

void DWCi_Auth_SetError(s32 error) {
    OS_LockMutex(gDwcAuth.work->mutex);
    gDwcAuth.work->error = error;
    OS_UnlockMutex(gDwcAuth.work->mutex);
}
