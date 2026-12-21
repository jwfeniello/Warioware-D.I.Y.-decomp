#include "wwdiy/multiplayer.h"

/* Sets a handle's progress to `progress`, at most its size. The pointer to
 * the smaller value (as std::min returns it) is kept: comparing the values
 * directly compiles differently. */
void SetMpHandleProgress(MpSRHandle *handle, unsigned progress) {

    unsigned *smaller;

    if (progress < handle->size) {
        smaller = &progress;
    } else {
        smaller = &handle->size;
    }
    handle->progress = *smaller;
}
