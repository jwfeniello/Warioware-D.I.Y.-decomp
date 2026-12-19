/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Auth_SetError ov030_02210b58_usa_m2c_sweep_sp2p4_natural
#define gDwcAuth target_02252744
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
/* NAMES END */
#include "wwdiy/dwc_core.h"

void OS_LockMutex();
void OS_UnlockMutex();
extern DwcAuth gDwcAuth;

void DWCi_Auth_SetError(s32 error) {
    OS_LockMutex(gDwcAuth.work->mutex);
    gDwcAuth.work->error = error;
    OS_UnlockMutex(gDwcAuth.work->mutex);
}
