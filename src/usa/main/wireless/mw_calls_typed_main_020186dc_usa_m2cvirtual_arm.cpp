/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMpHandle main_020186dc_usa_m2cvirtual
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern "C" void MpAssertFailed(int line);

/* Resets a handle (IMpSRHandle) to IDLE: asserts that it is not busy, calls
 * its onReset hook, then clears the progress counters and flags. */
extern "C" void ResetMpHandle(MpSRHandle *handle) {
    int busy;
    int state;

    state = handle->state;
    busy = 1;
    if ((state != MP_HANDLE_REGISTERED) && (state != MP_HANDLE_ACTIVE)) {
        busy = 0;
    }
    if (busy != 0) {
        MpAssertFailed(493);
    }
    MP_VIRTUALS(handle)->onReset();
    handle->progress = 0;
    handle->finished = 0;
    handle->succeeded = 0;
    handle->packetIndex = 0;
    handle->window = 0;
    handle->doneMask = 0;
    handle->state = MP_HANDLE_IDLE;
}
