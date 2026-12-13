/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMpHandleRegistered main_02018774_usa_state_transition
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern void MpAssertFailed(int line);

/* Registers a handle (IDLE -> REGISTERED) or unregisters it: REGISTERED
 * goes back to IDLE, ACTIVE ends as DONE or FAILED by its succeeded flag.
 * Any other state fails an assertion. */
void SetMpHandleRegistered(MpSRHandle *handle, short registered) {
    if (registered) {
        if (handle->state != MP_HANDLE_IDLE)
            MpAssertFailed(529);
        handle->state = MP_HANDLE_REGISTERED;
        return;
    }

    int next = MP_HANDLE_IDLE;
    if (handle->state != MP_HANDLE_REGISTERED) {
        if (handle->state == MP_HANDLE_ACTIVE) {
            if (handle->succeeded)
                next = MP_HANDLE_DONE;
            else
                next = MP_HANDLE_FAILED;
        } else {
            MpAssertFailed(545);
        }
    }
    handle->state = next;
}
