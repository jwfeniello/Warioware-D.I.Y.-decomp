/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadFrameRecord main_020b66c8_usa_recovered_locals
#define DecodeUnsignedNumber target_020b4a08
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern u8 *DecodeUnsignedNumber(u8 *data, u32 *number);

#define RECORD_SAVES_ARGUMENTS 0x20
#define RECORD_HAS_FRAME_POINTER 0x40 /* then a second number follows the frame size */
#define RECORD_FRAME_POINTER_R7 0x80
#define LR_BIT 0x4000
/* Volatile, so that both stores of it stay apart as in the code. */
#define FRAME(state) (*(u8 *volatile *)&(state)->frame)

/* Reads the start of a function's exception record: how its stack frame is
 * made up. Sets the base of its variables. */
void ReadFrameRecord(ThrowState *state, UnwindInfo *info) {
    u8 *record = info->record;
    u8 flags = *(volatile u8 *)record;
    int hasFramePointer = flags & RECORD_HAS_FRAME_POINTER;
    int framePointerIsR7;
    u8 *data;

    state->hasFramePointer = hasFramePointer ? TRUE : FALSE;
    state->savesArguments = flags & RECORD_SAVES_ARGUMENTS ? TRUE : FALSE;
    framePointerIsR7 = flags & RECORD_FRAME_POINTER_R7;
    state->framePointerIsR7 = framePointerIsR7 ? TRUE : FALSE;
    /* r4 to r11, one bit each, and always the return address */
    state->savedRegisters = ((volatile u8 *)record)[1] << 4;
    state->savedRegisters |= LR_BIT;
    data = DecodeUnsignedNumber(record + 2, &state->frameSize);
    if (hasFramePointer) {
        DecodeUnsignedNumber(data, &state->alignment);
    }
    if (hasFramePointer) {
        if (framePointerIsR7) {
            FRAME(state) = (u8 *)state->registers[7];
        } else {
            FRAME(state) = (u8 *)state->registers[11];
        }
        return;
    }
    FRAME(state) = state->stackPointer;
}
