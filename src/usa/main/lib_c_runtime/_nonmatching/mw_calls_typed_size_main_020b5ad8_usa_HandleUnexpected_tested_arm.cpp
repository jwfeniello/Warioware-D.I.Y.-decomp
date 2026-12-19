/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterUnexpectedHandler main_020b5ad8_usa_HandleUnexpected
#define ExecuteUnwindActions target_020b4fa4
#define RestoreExceptionContextAndJump target_020b67b8
/* NAMES END */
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
 * the one with the list, where the compiler put a call of __unexpected. */
extern "C" void EnterUnexpectedHandler(ThrowState *state, UnwindInfo *info, Specification *specification,
                                       u8 *action) {
    u8 *stop = action;
    ExecuteUnwindActions(state, info, stop);
    CatchInfo *caught = (CatchInfo *)(state->frame + specification->catchInfo);
    caught->object = state->object;
    caught->type = state->type;
    caught->destructor = state->destructor;
    caught->specification = stop;
    RestoreExceptionContextAndJump(state, info, info->function + specification->handler);
}
