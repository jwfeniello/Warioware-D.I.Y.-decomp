/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindExceptionHandler main_020b5b38_usa_FindExceptionHandler
#define DecodeUnsignedNumber target_020b4a08
#define DecodeSignedNumber target_020b497c
#define GetUnwindAction target_020b4c00
#define NextUnwindAction target_020b4c1c
#define std_terminate target_020b646c
#define EnterUnexpectedHandler target_020b5ad8
#define ThrowCatchCompare target_020b64bc
#define IsInSpecification target_020b59a8
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" {
u8 *DecodeUnsignedNumber(u8 *data, unsigned *number);
u8 *DecodeSignedNumber(u8 *data, int *number);
int GetUnwindAction(ActionIterator *iterator);
int NextUnwindAction(ActionIterator *iterator);
void std_terminate(void);
void EnterUnexpectedHandler(ThrowState *state, UnwindInfo *info, void *specification, u8 *action);
int ThrowCatchCompare(void *thrown, void *wanted, int *offset);
int IsInSpecification(void *type, void *specification);
}

/* Looks up the stack for the catch block that takes the exception and returns
 * its action. `offset` gets the distance to the base class it wants. Nothing
 * is destroyed yet: without a catch block the program ends here. */
extern "C" u8 *FindExceptionHandler(ThrowState *state, UnwindInfo *info, int *offset) {
    ActionIterator iterator;
    iterator.info = *info;
    iterator.state = *state;
    int action = GetUnwindAction(&iterator);

    for (;;) {
        switch (action) {
        case ACTION_CATCH: {
            u8 *current = iterator.info.action;
            struct CatchBlock {
                void *type;        /* NULL for catch (...) */
                unsigned handler;
                int catchInfo;
            } block;

            block.type = (void *)UNALIGNED_WORD(current + 1);
            u8 *data = DecodeUnsignedNumber(current + 5, &block.handler);
            DecodeSignedNumber(data, &block.catchInfo);
            if (!ThrowCatchCompare(state->type, block.type, offset)) {
                break;
            }
            goto found;
        }
        case ACTION_SPECIFICATION: {
            struct Specification {
                unsigned count;
                unsigned handler;
                int catchInfo;
                u8 *types;
            } specification;

            u8 *data = DecodeUnsignedNumber(iterator.info.action + 1, &specification.count);
            data = DecodeUnsignedNumber(data, &specification.handler);
            specification.types = DecodeSignedNumber(data, &specification.catchInfo);
            if (!IsInSpecification(state->type, &specification)) {
                EnterUnexpectedHandler(state, info, &specification, iterator.info.action);
            }
            break;
        }
        case ACTION_BRANCH:
        case ACTION_TERMINATE:
        default:
            std_terminate();
            goto found;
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
        case ACTION_ACTIVE_CATCH:
        case ACTION_CALL_WITH_ADDRESS:
        case ACTION_CALL_WITH_MEMBER:
        case ACTION_DESTROY_PARTIAL_ARRAY:
        case ACTION_SKIP:
            break;
        }
        action = NextUnwindAction(&iterator);
    }
found:
    return iterator.info.action;
}
