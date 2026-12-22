#include "wwdiy/nitro_libs.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern SndCommandWork gSndCommandWork;

/* Number of command blocks that are not in use. */
int SND_CountFreeCommand(void) {
    u32 state = OS_DisableInterrupts();
    int count = 0;
    SndCommandBlock *command = gSndCommandWork.freeList;

    while (command != NULL) {
        command = command->next;
        count++;
    }
    OS_RestoreInterrupts(state);
    return count;
}
