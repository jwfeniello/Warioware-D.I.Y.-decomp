/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SND_PauseSeq main_02095f0c_usa_context
#define PushCommand_impl target_020962ac
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void PushCommand_impl(int command, u32 value0, u32 value1, u32 value2, u32 value3);

/* Pauses a sequence or lets it run on. */
void SND_PauseSeq(int playerNo, BOOL pause) {
    PushCommand_impl(SND_COMMAND_PAUSE_SEQ, playerNo, pause, 0, 0);
}
