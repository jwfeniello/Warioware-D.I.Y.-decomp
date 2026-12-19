/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExecuteUnwindActions main_020b4fa4_usa_ExecuteUnwindActions
#define DecodeSignedNumber target_020b497c
#define DecodeUnsignedNumber target_020b4a08
#define std_terminate target_020b646c
#define RestoreUnwindRegisters target_020b666c
#define FindExceptionRecord target_020b4af8
#define ReadFrameRecord target_020b66c8
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" {
/* The comparison sees 020b666c read r2; retail always holds the null action
 * pointer there, so it is passed here. */
u8 *RestoreUnwindRegisters(ThrowState *state, UnwindInfo *info, u8 *action);
void FindExceptionRecord(u8 *address, UnwindInfo *info);
void std_terminate(void);
void ReadFrameRecord(ThrowState *state, UnwindInfo *info);
u8 *DecodeSignedNumber(u8 *data, u32 *number);
u8 *DecodeUnsignedNumber(u8 *data, u32 *number);
}

/* Destructors take a second argument that says what to destroy: -1 for a
 * whole object, 0 for a base class. */
typedef void (*Destructor)(u32 object, u32 what);
typedef void (*DeleteFunction)(u32 memory);
#define WHOLE_OBJECT ((u32)-1)
#define BASE_CLASS 0

#define FLAG_IN_REGISTER 0x20      /* the pointer is in a register, else in the frame */
#define CONDITION_IN_REGISTER 0x40
#define LAST_ACTION 0x80
#define REGISTER(number) (state->registers[number])
/* The value of a variable: `place` is the register or the offset. */
#define VARIABLE(inRegister, place) ((inRegister) ? REGISTER(place) : *(u32 *)(state->frame + (place)))

/* One of the numbers by its place on the retail stack, which starts at 4. The
 * draft handles "base" and "member" together this way; retail has a case for
 * each. */
#define WORD(place) (numbers.words[((place) - 4) / 4])

/* Works off the actions of the functions on the way up the stack until it
 * reaches `stop`, the catch block or the broken throw() list: destroys the
 * variables, frees the memory. */
extern "C" void ExecuteUnwindActions(ThrowState *state, UnwindInfo *info, u8 *stop) {
    union {
        struct {
            UnwindOperands operands;
            u32 branch;
        };
        u32 words[40];
    } numbers;
#define operands numbers.operands
    for (;;) {
        u8 *current;
        while ((current = info->action) == 0) {
            FindExceptionRecord(RestoreUnwindRegisters(state, info, current), info);
            if (info->record == 0)
                std_terminate();
            ReadFrameRecord(state, info);
        }
        u8 action = *current;
        switch (action & 31) {
        case ACTION_BRANCH:
            DecodeSignedNumber(current + 1, &numbers.branch);
            info->action = info->action + numbers.branch;
            break;
        case ACTION_DESTROY_LOCAL: {
            u8 *data = DecodeSignedNumber(current + 1, &operands.local.offset);
            ((Destructor)UNALIGNED_WORD(data))((u32)(state->frame + operands.local.offset), WHOLE_OBJECT);
            info->action = data + 4;
            break;
        }
        case ACTION_DESTROY_LOCAL_IF: {
            int inRegister = action & CONDITION_IN_REGISTER;
            u8 *data = DecodeSignedNumber(current + 1, &operands.localIf.condition);
            data = DecodeSignedNumber(data, &operands.localIf.offset);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u8 condition = inRegister ? (u8)REGISTER(operands.localIf.condition)
                                      : *(state->frame + operands.localIf.condition);
            if (condition)
                destructor((u32)(state->frame + operands.localIf.offset), WHOLE_OBJECT);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_POINTER: {
            int inRegister = action & FLAG_IN_REGISTER;
            u8 *data = DecodeSignedNumber(current + 1, &operands.pointer.pointer);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            destructor(VARIABLE(inRegister, operands.pointer.pointer), WHOLE_OBJECT);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_ARRAY: {
            u8 *data = DecodeSignedNumber(current + 1, &operands.array.offset);
            data = DecodeUnsignedNumber(data, &operands.array.count);
            data = DecodeUnsignedNumber(data, &operands.array.size);
            u32 left = operands.array.count;
            u8 *element = state->frame + operands.array.offset + left * operands.array.size;
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            if (left) {
                do {
                    element -= operands.array.size;
                    destructor((u32)element, WHOLE_OBJECT);
                } while (--left);
            }
            info->action = next;
            break;
        }
        case ACTION_DESTROY_BASE:
        case ACTION_DESTROY_MEMBER: {
            int inRegister = action & FLAG_IN_REGISTER;
            int kind = action & 31;
            u8 *data = DecodeSignedNumber(current + 1, &WORD(kind == ACTION_DESTROY_BASE ? 0x7c : 0x74));
            data = DecodeSignedNumber(data, &WORD(kind == ACTION_DESTROY_BASE ? 0x80 : 0x78));
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u32 pointer = kind == ACTION_DESTROY_BASE ? operands.base.pointer : operands.member.pointer;
            u32 offset = kind == ACTION_DESTROY_BASE ? operands.base.offset : operands.member.offset;
            destructor(VARIABLE(inRegister, pointer) + offset, kind == ACTION_DESTROY_BASE ? BASE_CLASS : WHOLE_OBJECT);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_MEMBER_IF: {
            int inRegister = action & FLAG_IN_REGISTER;
            u8 *data = DecodeSignedNumber(current + 1, &operands.memberIf.condition);
            data = DecodeSignedNumber(data, &operands.memberIf.pointer);
            data = DecodeSignedNumber(data, &operands.memberIf.offset);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            short condition = (action & CONDITION_IN_REGISTER)
                                  ? (short)REGISTER(operands.memberIf.condition)
                                  : *(short *)(state->frame + operands.memberIf.condition);
            if (condition)
                destructor(VARIABLE(inRegister, operands.memberIf.pointer) + operands.memberIf.offset, WHOLE_OBJECT);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_MEMBER_ARRAY: {
            int inRegister = action & FLAG_IN_REGISTER;
            u8 *data = DecodeSignedNumber(current + 1, &operands.memberArray.pointer);
            data = DecodeSignedNumber(data, &operands.memberArray.offset);
            data = DecodeUnsignedNumber(data, &operands.memberArray.count);
            data = DecodeUnsignedNumber(data, &operands.memberArray.size);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u32 element = VARIABLE(inRegister, operands.memberArray.pointer) + operands.memberArray.offset;
            u32 left = operands.memberArray.count;
            element += left * operands.memberArray.size;
            if (left) {
                do {
                    element -= operands.memberArray.size;
                    destructor(element, WHOLE_OBJECT);
                } while (--left);
            }
            info->action = next;
            break;
        }
        case ACTION_DELETE: {
            int inRegister = action & FLAG_IN_REGISTER;
            u8 *data = DecodeSignedNumber(current + 1, &operands.deletePointer.pointer);
            DeleteFunction deleteFunction = (DeleteFunction)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            deleteFunction(VARIABLE(inRegister, operands.deletePointer.pointer));
            info->action = next;
            break;
        }
        case ACTION_DELETE_IF: {
            int inRegister = action & FLAG_IN_REGISTER;
            u8 *data = DecodeSignedNumber(current + 1, &operands.deleteIf.condition);
            data = DecodeSignedNumber(data, &operands.deleteIf.pointer);
            DeleteFunction deleteFunction = (DeleteFunction)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u8 condition = (action & CONDITION_IN_REGISTER) ? (u8)REGISTER(operands.deleteIf.condition)
                                                            : *(state->frame + operands.deleteIf.condition);
            if (condition)
                deleteFunction(VARIABLE(inRegister, operands.deleteIf.pointer));
            info->action = next;
            break;
        }
        case ACTION_CATCH: {
            if (stop == current)
                return;
            u8 *data = DecodeUnsignedNumber(current + 5, &operands.catchBlock.handler);
            info->action = DecodeSignedNumber(data, &operands.catchBlock.catchInfo);
            break;
        }
        case ACTION_ACTIVE_CATCH: {
            /* The catch block is left: destroy what it had caught. When that is
             * the object on its way now, its destructor is kept for later. */
            u8 *data = DecodeSignedNumber(current + 1, &operands.activeCatch.catchInfo);
            u32 *caught = (u32 *)(state->frame + operands.activeCatch.catchInfo);
            u32 destructor = caught[2];
            if (destructor) {
                if (*(u32 *)&state->object == caught[0])
                    *(u32 *)&state->destructor = destructor;
                else
                    ((Destructor)destructor)(caught[0], WHOLE_OBJECT);
            }
            info->action = data;
            break;
        }
        case ACTION_SPECIFICATION: {
            if (stop == current)
                return;
            u8 *data = DecodeUnsignedNumber(current + 1, &operands.specification.count);
            data = DecodeUnsignedNumber(data, &operands.specification.handler);
            data = DecodeSignedNumber(data, &operands.specification.catchInfo);
            info->action = data + operands.specification.count * 4;
            break;
        }
        case ACTION_CALL_WITH_ADDRESS: {
            int inRegister = action & FLAG_IN_REGISTER;
            u8 *data = DecodeSignedNumber(current + 1, &operands.callWithAddress.pointer);
            data = DecodeSignedNumber(data, &operands.callWithAddress.offset);
            operands.callWithAddress.address = UNALIGNED_WORD(data);
            data = DecodeSignedNumber(data + 4, &operands.callWithAddress.addend);
            Destructor function = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            function(VARIABLE(inRegister, operands.callWithAddress.pointer) + operands.callWithAddress.offset,
                     operands.callWithAddress.address + operands.callWithAddress.addend);
            info->action = next;
            break;
        }
        case ACTION_CALL_WITH_MEMBER: {
            int inRegister = action & FLAG_IN_REGISTER;
            u8 *data = DecodeSignedNumber(current + 1, &operands.callWithMember.pointer);
            data = DecodeSignedNumber(data, &operands.callWithMember.offset);
            int argumentInRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &operands.callWithMember.argument);
            data = DecodeSignedNumber(data, &operands.callWithMember.argumentOffset);
            Destructor function = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u32 pointer = VARIABLE(inRegister, operands.callWithMember.pointer);
            u32 argument = VARIABLE(argumentInRegister, operands.callWithMember.argument);
            function(pointer + operands.callWithMember.offset, argument + operands.callWithMember.argumentOffset);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_PARTIAL_ARRAY: {
            /* an array whose constructor was interrupted */
            int inRegister = action & FLAG_IN_REGISTER;
            u8 *data = DecodeSignedNumber(current + 1, &operands.partialArray.array);
            int lengthInRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &operands.partialArray.length);
            data = DecodeUnsignedNumber(data, &operands.partialArray.size);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u32 array = VARIABLE(inRegister, operands.partialArray.array);
            u32 length = VARIABLE(lengthInRegister, operands.partialArray.length);
            u32 element = array + length;
            u32 left = length / operands.partialArray.size;
            if (left) {
                do {
                    element -= operands.partialArray.size;
                    destructor(element, WHOLE_OBJECT);
                } while (--left);
            }
            info->action = next;
            break;
        }
        case ACTION_SKIP:
            info->action = DecodeSignedNumber(current + 1, &operands.skip.value);
            break;
        default:
            std_terminate();
            break;
        }
        if (action & LAST_ACTION)
            info->action = 0;
    }
#undef operands
}
