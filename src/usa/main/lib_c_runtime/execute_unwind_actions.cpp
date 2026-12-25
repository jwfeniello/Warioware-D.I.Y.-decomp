#include "wwdiy/nitro_libs.h"

extern "C" {
u8 *RestoreUnwindRegisters(ThrowState *state, UnwindInfo *info);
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

/* Bits next to the number of the action. */
#define FLAG_IN_REGISTER 0x20      /* the pointer is in a register, else in the frame */
#define CONDITION_IN_REGISTER 0x40
#define LAST_ACTION 0x80

/* A variable's place is the number of its register or its offset in the frame. */
#define REGISTER(place) (state->registers[place])
#define FRAME_WORD(place) (*(u32 *)(state->frame + (place)))
#define VARIABLE(inRegister, place) ((inRegister) ? REGISTER(place) : FRAME_WORD(place))

/* Works off the actions of the functions on the way up the stack until it
 * reaches `stop`, the catch block or the broken throw() list: destroys the
 * variables, frees the memory. Behind each action's first byte are its numbers
 * and the address of the function to call. No exception may leave this function
 * itself: that is what the pragma says. */
extern "C" void ExecuteUnwindActions(ThrowState *state, UnwindInfo *info, u8 *stop) {
#pragma exception_terminate
    for (;;) {
        if (info->action == 0) {
            FindExceptionRecord(RestoreUnwindRegisters(state, info), info);
            if (info->record == 0)
                std_terminate();
            ReadFrameRecord(state, info);
            if (info->action == 0)
                continue;
        }
        u8 action = *info->action;
        switch (action & 31) {
        case ACTION_BRANCH: {
            u32 distance;
            DecodeSignedNumber(info->action + 1, &distance);
            info->action = info->action + distance;
            break;
        }
        case ACTION_DESTROY_LOCAL: {
            u32 offset;
            u8 *data = DecodeSignedNumber(info->action + 1, &offset);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            destructor((u32)(state->frame + offset), WHOLE_OBJECT);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_LOCAL_IF: {
            u32 offset;
            u32 conditionPlace;
            u8 *data = info->action;
            int inRegister = *data++ & CONDITION_IN_REGISTER;
            data = DecodeSignedNumber(data, &conditionPlace);
            data = DecodeSignedNumber(data, &offset);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u8 condition = inRegister ? (u8)REGISTER(conditionPlace) : *(state->frame + conditionPlace);
            if (condition)
                destructor((u32)(state->frame + offset), WHOLE_OBJECT);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_POINTER: {
            u32 pointerPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &pointerPlace);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            destructor(VARIABLE(inRegister, pointerPlace), WHOLE_OBJECT);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_ARRAY: {
            u8 *element;
            u32 size;
            u32 count;
            u32 offset;
            u8 *data = DecodeSignedNumber(info->action + 1, &offset);
            data = DecodeUnsignedNumber(data, &count);
            data = DecodeUnsignedNumber(data, &size);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            element = state->frame + offset;
            u32 left = count;
            element += left * size;
            for (; left; left--) {
                element -= size;
                destructor((u32)element, WHOLE_OBJECT);
            }
            info->action = next;
            break;
        }
        case ACTION_DESTROY_BASE: {
            u32 offset;
            u32 pointerPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &pointerPlace);
            data = DecodeSignedNumber(data, &offset);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u32 object = VARIABLE(inRegister, pointerPlace);
            destructor(object + offset, BASE_CLASS);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_MEMBER: {
            u32 offset;
            u32 pointerPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &pointerPlace);
            data = DecodeSignedNumber(data, &offset);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u32 object = VARIABLE(inRegister, pointerPlace);
            destructor(object + offset, WHOLE_OBJECT);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_MEMBER_IF: {
            u32 offset;
            u32 pointerPlace;
            u32 conditionPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &conditionPlace);
            data = DecodeSignedNumber(data, &pointerPlace);
            data = DecodeSignedNumber(data, &offset);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            short condition = (action & CONDITION_IN_REGISTER) ? (short)REGISTER(conditionPlace)
                                                              : *(short *)(state->frame + conditionPlace);
            if (condition) {
                u32 object = VARIABLE(inRegister, pointerPlace);
                destructor(object + offset, WHOLE_OBJECT);
            }
            info->action = next;
            break;
        }
        case ACTION_DESTROY_MEMBER_ARRAY: {
            u32 element;
            u32 size;
            u32 count;
            u32 offset;
            u32 pointerPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &pointerPlace);
            data = DecodeSignedNumber(data, &offset);
            data = DecodeUnsignedNumber(data, &count);
            data = DecodeUnsignedNumber(data, &size);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            if (inRegister) {
                u32 object = REGISTER(pointerPlace);
                element = object + offset;
            } else {
                u32 object = FRAME_WORD(pointerPlace);
                element = object + offset;
            }
            u32 left = count;
            element += left * size;
            for (; left; left--) {
                element -= size;
                destructor(element, WHOLE_OBJECT);
            }
            info->action = next;
            break;
        }
        case ACTION_DELETE: {
            u32 pointerPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &pointerPlace);
            DeleteFunction deleteFunction = (DeleteFunction)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            deleteFunction(VARIABLE(inRegister, pointerPlace));
            info->action = next;
            break;
        }
        case ACTION_DELETE_IF: {
            u32 pointerPlace;
            u32 conditionPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &conditionPlace);
            data = DecodeSignedNumber(data, &pointerPlace);
            DeleteFunction deleteFunction = (DeleteFunction)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u8 condition = (action & CONDITION_IN_REGISTER) ? (u8)REGISTER(conditionPlace)
                                                            : *(state->frame + conditionPlace);
            if (condition)
                deleteFunction(VARIABLE(inRegister, pointerPlace));
            info->action = next;
            break;
        }
        case ACTION_CATCH: {
            u32 catchInfo;
            u32 handler;
            if (stop == info->action)
                return;
            u8 *data = DecodeUnsignedNumber(info->action + 5, &handler);
            info->action = DecodeSignedNumber(data, &catchInfo);
            break;
        }
        case ACTION_ACTIVE_CATCH: {
            /* The catch block is left: destroy what it had caught. When that is
             * the object on its way now, its destructor is kept for later. */
            u32 catchInfo;
            u8 *data = DecodeSignedNumber(info->action + 1, &catchInfo);
            CatchInfo *caught = (CatchInfo *)(state->frame + catchInfo);
            if (caught->destructor) {
                if (state->object == caught->object)
                    state->destructor = caught->destructor;
                else
                    ((Destructor)caught->destructor)((u32)caught->object, WHOLE_OBJECT);
            }
            info->action = data;
            break;
        }
        case ACTION_SPECIFICATION: {
            u32 catchInfo;
            u32 handler;
            u32 count;
            if (stop == info->action)
                return;
            u8 *data = DecodeUnsignedNumber(info->action + 1, &count);
            data = DecodeUnsignedNumber(data, &handler);
            data = DecodeSignedNumber(data, &catchInfo);
            info->action = data + count * 4;
            break;
        }
        case ACTION_CALL_WITH_ADDRESS: {
            struct { u32 addend, address; } argument;
            u32 offset;
            u32 pointerPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &pointerPlace);
            data = DecodeSignedNumber(data, &offset);
            argument.address = UNALIGNED_WORD(data);
            data += 4;
            data = DecodeSignedNumber(data, &argument.addend);
            Destructor function = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u32 object = VARIABLE(inRegister, pointerPlace);
            function(object + offset, argument.address + argument.addend);
            info->action = next;
            break;
        }
        case ACTION_CALL_WITH_MEMBER: {
            int argumentInRegister;
            u32 argumentOffset;
            u32 offset;
            u32 argumentPlace;
            u32 pointerPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &pointerPlace);
            data = DecodeSignedNumber(data, &offset);
            argumentInRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &argumentPlace);
            data = DecodeSignedNumber(data, &argumentOffset);
            Destructor function = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
            u32 object = VARIABLE(inRegister, pointerPlace);
            u32 argument = VARIABLE(argumentInRegister, argumentPlace);
            function(object + offset, argument + argumentOffset);
            info->action = next;
            break;
        }
        case ACTION_DESTROY_PARTIAL_ARRAY: {
            /* an array whose constructor was interrupted */
            u32 element;
            u32 size;
            u32 lengthPlace;
            u32 arrayPlace;
            u8 *data = info->action;
            int inRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &arrayPlace);
            int lengthInRegister = *data++ & FLAG_IN_REGISTER;
            data = DecodeSignedNumber(data, &lengthPlace);
            data = DecodeUnsignedNumber(data, &size);
            Destructor destructor = (Destructor)UNALIGNED_WORD(data);
            u8 *next = data + 4;
             if (inRegister)
                element = REGISTER(arrayPlace);
            else
                element = FRAME_WORD(arrayPlace);
            u32 length = VARIABLE(lengthInRegister, lengthPlace);
            element += length;
            u32 left = length / size;
            for (; left; left--) {
                element -= size;
                destructor(element, WHOLE_OBJECT);
            }
            info->action = next;
            break;
        }
        case ACTION_SKIP: {
            u32 value;
            info->action = DecodeSignedNumber(info->action + 1, &value);
            break;
        }
        default:
            std_terminate();
            break;
        }
        if (action & LAST_ACTION)
            info->action = 0;
    }
}
