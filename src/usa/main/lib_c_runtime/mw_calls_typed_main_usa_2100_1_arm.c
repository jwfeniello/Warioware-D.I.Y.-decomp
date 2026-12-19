/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillCatchInfo main_020b5d14_usa_typed
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* Fills in what the catch block gets. A type name that starts with '*' is that
 * of a pointer to a class: then the pointer is adjusted to the base class,
 * otherwise the address of the object is. */
void FillCatchInfo(ThrowState *state, int frameOffset, int baseOffset) {
    CatchInfo *caught = (CatchInfo *)(state->frame + frameOffset);

    caught->object = state->object;
    caught->type = state->type;
    caught->destructor = state->destructor;
    if (*(u8 *)state->type == '*') {
        caught->caught = &caught->caughtPointer;
        caught->caughtPointer = (void *)(*(u32 *)state->object + baseOffset);
    } else {
        caught->caught = (u8 *)state->object + baseOffset;
    }
}
