/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleThrow main_020b5d70_usa_ThrowHandler
#define std_terminate target_020b646c
#define FindExceptionRecord target_020b4af8
#define ReadFrameRecord target_020b66c8
#define FindMostRecentException target_020b5854
#define FindExceptionHandler target_020b5b38
#define DecodeUnsignedNumber target_020b4a08
#define DecodeSignedNumber target_020b497c
#define ExecuteUnwindActions target_020b4fa4
#define FillCatchInfo target_020b5d14
#define RestoreExceptionContextAndJump target_020b67b8
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" {
void FindExceptionRecord(void *address, UnwindInfo *info);
void std_terminate(void);
void ReadFrameRecord(ThrowState *state, UnwindInfo *info);
CatchInfo *FindMostRecentException(ThrowState *state, UnwindInfo *info);
u8 *FindExceptionHandler(ThrowState *state, UnwindInfo *info, int *offset);
u8 *DecodeUnsignedNumber(u8 *data, unsigned *number);
u8 *DecodeSignedNumber(u8 *data, int *number);
void ExecuteUnwindActions(ThrowState *state, UnwindInfo *info, u8 *stop);
void FillCatchInfo(ThrowState *state, int frameOffset, int baseOffset);
void RestoreExceptionContextAndJump(ThrowState *state, UnwindInfo *info, u8 *address);
}

/* Does what "throw" means: finds the catch block, destroys everything on the
 * way to it and goes on there. Does not return. ThrowException and __rethrow
 * fill in the state. */
extern "C" void HandleThrow(ThrowState *state) {
    UnwindInfo info;

    FindExceptionRecord(state->address, &info);
    if (!info.record) {
        std_terminate();
    }
    ReadFrameRecord(state, &info);
    if (state->type) {
        state->rethrown = NULL;
    } else {
        state->rethrown = FindMostRecentException(state, &info);
        if (!state->rethrown) {
            std_terminate();
        }
    }
    int baseOffset;
    u8 *action = FindExceptionHandler(state, &info, &baseOffset);

    struct CatchBlock {
        unsigned type;
        unsigned handler;          /* offset in the function */
        int catchInfo;             /* offset in the frame */
    } block;

    block.type = UNALIGNED_WORD(action + 1);
    u8 *data = DecodeUnsignedNumber(action + 5, &block.handler);
    DecodeSignedNumber(data, &block.catchInfo);
    ExecuteUnwindActions(state, &info, action);
    FillCatchInfo(state, block.catchInfo, baseOffset);
    RestoreExceptionContextAndJump(state, &info, info.function + block.handler);
}
