/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMpHandleProgress main_02018b30_usa_operand_order
/* NAMES END */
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
