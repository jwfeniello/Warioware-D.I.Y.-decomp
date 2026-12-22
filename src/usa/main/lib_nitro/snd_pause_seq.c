#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"


/* Pauses a sequence or lets it run on. */
void SND_PauseSeq(int playerNo, BOOL pause) {
    PushCommand_impl(SND_COMMAND_PAUSE_SEQ, playerNo, pause, 0, 0);
}
