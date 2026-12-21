#include "wwdiy/nitro_libs.h"

extern SndCommandWork gSndCommandWork;
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);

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
