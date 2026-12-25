#include "wwdiy/nitro_libs.h"

/* A function's throw() list. */
struct Specification {
    unsigned count;                /* 0x00 */
    int handler;                   /* 0x04 offset in the function: the call of __unexpected */
    int catchInfo;                 /* 0x08 offset in the frame */
};

extern "C" {
void ExecuteUnwindActions(ThrowState *state, UnwindInfo *info, u8 *stop);
void RestoreExceptionContextAndJump(ThrowState *state, UnwindInfo *info, u8 *address);
}

/* An exception broke a throw() list: leaves the functions below and goes on in
 * the one with the list, where the compiler put a call of __unexpected. No
 * exception may leave this function itself: that is what the pragma says. */
extern "C" void EnterUnexpectedHandler(ThrowState *state, UnwindInfo *info, Specification *specification,
                                       u8 *action) {
#pragma exception_terminate
    u8 *stop = action;
    ExecuteUnwindActions(state, info, stop);
    CatchInfo *caught = (CatchInfo *)(state->frame + specification->catchInfo);
    caught->object = state->object;
    caught->type = state->type;
    caught->destructor = state->destructor;
    caught->specification = stop;
    RestoreExceptionContextAndJump(state, info, info->function + specification->handler);
}
