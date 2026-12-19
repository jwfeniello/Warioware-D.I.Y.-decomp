/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NextUnwindAction main_020b4c1c_usa_NextAction
#define DecodeSignedNumber target_020b497c
#define DecodeUnsignedNumber target_020b4a08
#define RestoreUnwindRegisters target_020b666c
#define FindExceptionRecord target_020b4af8
#define ReadFrameRecord target_020b66c8
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" {
void *RestoreUnwindRegisters(ThrowState *state, UnwindInfo *info);
void FindExceptionRecord(void *address, UnwindInfo *info);
void ReadFrameRecord(ThrowState *state, UnwindInfo *info);
u8 *DecodeSignedNumber(u8 *data, u32 *number);
u8 *DecodeUnsignedNumber(u8 *data, u32 *number);
}

/* Bytes of the address of the function to call, which ends most actions. */
#define FUNCTION_SIZE 4
#define LAST_ACTION 0x80

/* Steps over the present action, and from the last one of a function to the
 * first one of the function that called it. Nothing is called. Returns the
 * kind of the new action, ACTION_NOT_FOUND when a function has no data. */
extern "C" int NextUnwindAction(ActionIterator *iterator) {
    struct {
        int branch;
        UnwindOperands operands;
    } numbers;
#define operands numbers.operands
retry:
    u8 *current = ((volatile ActionIterator *)iterator)->info.action;
    if (!current || (*current & LAST_ACTION)) {
        {
            void *address = RestoreUnwindRegisters(&iterator->state, &iterator->info);
            FindExceptionRecord(address, &iterator->info);
            if (!iterator->info.record) {
                return ACTION_NOT_FOUND;
            }
            ReadFrameRecord(&iterator->state, &iterator->info);
        }
        if (iterator->info.action) {
            goto finish;
        }
        goto retry;
    } else {
        switch (*current & 31) {
        case ACTION_DESTROY_LOCAL: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.local.offset);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DESTROY_LOCAL_IF: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.localIf.condition);
            data = DecodeSignedNumber(data, &operands.localIf.offset);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DESTROY_POINTER: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.pointer.pointer);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DESTROY_ARRAY: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.array.offset);
            data = DecodeUnsignedNumber(data, &operands.array.count);
            data = DecodeUnsignedNumber(data, &operands.array.size);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DESTROY_BASE: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.base.pointer);
            data = DecodeSignedNumber(data, &operands.base.offset);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DESTROY_MEMBER: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.member.pointer);
            data = DecodeSignedNumber(data, &operands.member.offset);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DESTROY_MEMBER_IF: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.memberIf.condition);
            data = DecodeSignedNumber(data, &operands.memberIf.pointer);
            data = DecodeSignedNumber(data, &operands.memberIf.offset);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DESTROY_MEMBER_ARRAY: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.memberArray.pointer);
            data = DecodeSignedNumber(data, &operands.memberArray.offset);
            data = DecodeUnsignedNumber(data, &operands.memberArray.count);
            data = DecodeUnsignedNumber(data, &operands.memberArray.size);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DELETE: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.deletePointer.pointer);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DELETE_IF: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.deleteIf.condition);
            data = DecodeSignedNumber(data, &operands.deleteIf.pointer);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_CATCH: {
            u8 *data = current + 1 + 4; /* the type name's address comes first */
            data = DecodeUnsignedNumber(data, &operands.catchBlock.handler);
            data = DecodeSignedNumber(data, &operands.catchBlock.catchInfo);
            iterator->info.action = data;
            break;
        }
        case ACTION_ACTIVE_CATCH: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.activeCatch.catchInfo);
            iterator->info.action = data;
            break;
        }
        case ACTION_SPECIFICATION: {
            u8 *data = current + 1;
            data = DecodeUnsignedNumber(data, &operands.specification.count);
            data = DecodeUnsignedNumber(data, &operands.specification.handler);
            data = DecodeSignedNumber(data, &operands.specification.catchInfo);
            iterator->info.action = data + operands.specification.count * 4;
            break;
        }
        case ACTION_CALL_WITH_ADDRESS: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.callWithAddress.pointer);
            data = DecodeSignedNumber(data, &operands.callWithAddress.offset);
            operands.callWithAddress.address = UNALIGNED_WORD(data);
            data += 4;
            data = DecodeSignedNumber(data, &operands.callWithAddress.addend);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_CALL_WITH_MEMBER: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.callWithMember.pointer);
            data = DecodeSignedNumber(data, &operands.callWithMember.offset);
            ++data; /* whether the argument is in a register */
            data = DecodeSignedNumber(data, &operands.callWithMember.argument);
            data = DecodeSignedNumber(data, &operands.callWithMember.argumentOffset);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_DESTROY_PARTIAL_ARRAY: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.partialArray.array);
            ++data; /* whether the length is in a register */
            data = DecodeSignedNumber(data, &operands.partialArray.length);
            data = DecodeUnsignedNumber(data, &operands.partialArray.size);
            iterator->info.action = data + FUNCTION_SIZE;
            break;
        }
        case ACTION_SKIP: {
            u8 *data = current + 1;
            data = DecodeSignedNumber(data, &operands.skip.value);
            iterator->info.action = data;
            break;
        }
        default:
            return ACTION_NOT_FOUND;
        }
    }
finish:
    int action;
    while ((action = (*iterator->info.action & 31)) == ACTION_BRANCH) {
        DecodeSignedNumber(iterator->info.action + 1, (u32 *)&numbers.branch);
        iterator->info.action += numbers.branch;
    }
    return action;
#undef operands
}
