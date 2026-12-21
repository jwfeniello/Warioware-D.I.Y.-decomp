#include "wwdiy/nitro_libs.h"

extern void PushCommand_impl(int command, u32 value0, u32 value1, u32 value2, u32 value3);

/* Pauses a sequence or lets it run on. */
void SND_PauseSeq(int playerNo, BOOL pause) {
    PushCommand_impl(SND_COMMAND_PAUSE_SEQ, playerNo, pause, 0, 0);
}
