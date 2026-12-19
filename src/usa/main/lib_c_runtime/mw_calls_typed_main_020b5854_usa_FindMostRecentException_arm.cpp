/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindMostRecentException main_020b5854_usa_FindMostRecentException
#define DecodeSignedNumber target_020b497c
#define GetUnwindAction target_020b4c00
#define NextUnwindAction target_020b4c1c
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" {
u8 *DecodeSignedNumber(u8 *data, int *number);
int GetUnwindAction(ActionIterator *iterator);
int NextUnwindAction(ActionIterator *iterator);
}

/* For "throw;" without an object: looks up the stack for the catch block that
 * is running and takes its exception to throw again. NULL when there is none. */
extern "C" CatchInfo *FindMostRecentException(ThrowState *state, UnwindInfo *info) {
    ActionIterator iterator;
    iterator.info = *info;
    iterator.state = *state;
    int action = GetUnwindAction(&iterator);

    while (true) {
        switch (action) {
        case ACTION_ACTIVE_CATCH:
            break;
        case ACTION_BRANCH:
        case ACTION_TERMINATE:
        default:
            return NULL;
        case ACTION_NONE:
        case ACTION_DESTROY_LOCAL:
        case ACTION_DESTROY_LOCAL_IF:
        case ACTION_DESTROY_POINTER:
        case ACTION_DESTROY_ARRAY:
        case ACTION_DESTROY_BASE:
        case ACTION_DESTROY_MEMBER:
        case ACTION_DESTROY_MEMBER_IF:
        case ACTION_DESTROY_MEMBER_ARRAY:
        case ACTION_DELETE:
        case ACTION_DELETE_IF:
        case ACTION_CATCH:
        case ACTION_SPECIFICATION:
        case ACTION_CALL_WITH_ADDRESS:
        case ACTION_CALL_WITH_MEMBER:
        case ACTION_DESTROY_PARTIAL_ARRAY:
            action = NextUnwindAction(&iterator);
            continue;
        }
        break;
    }
    int offset;
    DecodeSignedNumber(iterator.info.action + 1, &offset);
    CatchInfo *caught = (CatchInfo *)(iterator.state.frame + offset);
    state->type = caught->type;
    state->object = caught->object;
    state->destructor = NULL;      /* the catch block still has it */
    state->rethrown = caught;
    return caught;
}
