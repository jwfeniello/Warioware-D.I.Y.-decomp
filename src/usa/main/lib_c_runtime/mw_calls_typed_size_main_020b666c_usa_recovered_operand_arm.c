/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreUnwindRegisters main_020b666c_usa_recovered_operand
/* NAMES END */
#include "wwdiy/nitro_libs.h"

#define SAVED_ARGUMENTS_SIZE 16    /* r0 to r3 */
#define REGISTER_LR 14

/* Undoes a function's entry code: takes the registers it saved off the stack.
 * Afterwards the state is that of the caller; returns the address there. */
u32 RestoreUnwindRegisters(ThrowState *state) {
    int frameSize;
    u32 *saved;
    int number;
    int arguments;

    frameSize = state->frameSize;
    number = 15;
    if (state->savesArguments) {
        arguments = SAVED_ARGUMENTS_SIZE;
    } else {
        arguments = 0;
    }
    saved = (u32 *)((u32)state->frame + frameSize - arguments);
    do {
        if (state->savedRegisters & (1 << number)) {
            --saved;
            state->registers[number] = *saved;
        }
        number -= 1;
    } while (number >= 0);
    state->stackPointer = state->frame + frameSize;
    return state->registers[REGISTER_LR];
}
