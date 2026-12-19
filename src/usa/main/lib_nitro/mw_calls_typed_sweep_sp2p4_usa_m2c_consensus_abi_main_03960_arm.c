/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SND_CountFreeCommand main_02096898_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define gSndCommandWork target_021d4a20
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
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
